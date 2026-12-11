#pragma once

#include <vector>
#include <cmath>

// Deteksi nada gitar dengan algoritma YIN (de Cheveigné & Kawahara, 2002).
// Dipanggil dari message thread; tidak dipakai di audio thread.
namespace jnamp
{

struct PitchResult
{
    float frequency = 0.0f;   // Hz, 0 = tidak ada nada
    float clarity   = 0.0f;   // 0..1, makin tinggi makin yakin
    float level     = 0.0f;   // RMS sinyal
};

class PitchDetector
{
public:
    // sampleRate: rate buffer yang diberikan ke detect()
    PitchResult detect (const float* x, int n, double sampleRate, float minHz = 50.0f, float maxHz = 1400.0f)
    {
        PitchResult r;
        double sum = 0.0;
        for (int i = 0; i < n; ++i)
            sum += (double) x[i] * x[i];
        r.level = (float) std::sqrt (sum / (double) std::max (1, n));
        if (r.level < 0.0015f)            // kira-kira -56 dBFS: terlalu pelan
            return r;

        const int tauMin = std::max (2, (int) (sampleRate / maxHz));
        const int tauMax = std::min (n / 2, (int) (sampleRate / minHz));
        const int w = n - tauMax - 1;   // tau sampai tauMax+1 tetap di dalam buffer
        if (tauMax <= tauMin + 2 || w < 64)
            return r;

        d.assign ((size_t) tauMax + 2, 0.0f);
        for (int tau = 1; tau <= tauMax + 1; ++tau)
        {
            float acc = 0.0f;
            const float* a = x;
            const float* b = x + tau;
            for (int i = 0; i < w; ++i)
            {
                const float diff = a[i] - b[i];
                acc += diff * diff;
            }
            d[(size_t) tau] = acc;
        }

        // Cumulative mean normalised difference
        d[0] = 1.0f;
        float running = 0.0f;
        for (int tau = 1; tau <= tauMax + 1; ++tau)
        {
            running += d[(size_t) tau];
            d[(size_t) tau] = running > 0.0f ? d[(size_t) tau] * (float) tau / running : 1.0f;
        }

        int best = -1;
        for (int tau = tauMin; tau <= tauMax; ++tau)
        {
            if (d[(size_t) tau] < threshold)
            {
                while (tau + 1 <= tauMax && d[(size_t) tau + 1] < d[(size_t) tau])
                    ++tau;
                best = tau;
                break;
            }
        }
        if (best < 0)
            return r;

        // Interpolasi parabola untuk ketelitian sub-sampel
        const float y0 = d[(size_t) best - 1], y1 = d[(size_t) best], y2 = d[(size_t) best + 1];
        const float denom = y0 - 2.0f * y1 + y2;
        float shift = std::abs (denom) > 1.0e-9f ? 0.5f * (y0 - y2) / denom : 0.0f;
        shift = std::max (-1.0f, std::min (1.0f, shift));

        r.frequency = (float) (sampleRate / ((double) best + shift));
        r.clarity = std::max (0.0f, 1.0f - y1);
        return r;
    }

    float threshold = 0.15f;

private:
    std::vector<float> d;
};

// Nama nada & selisih cent dari frekuensi
struct NoteInfo
{
    int   midi = -1;       // nomor nada MIDI terdekat
    float cents = 0.0f;    // -50..+50
};

inline NoteInfo frequencyToNote (float hz, float a4 = 440.0f)
{
    NoteInfo n;
    if (hz <= 0.0f)
        return n;
    const float m = 69.0f + 12.0f * std::log2 (hz / a4);
    n.midi = (int) std::lround (m);
    n.cents = (m - (float) n.midi) * 100.0f;
    return n;
}

} // namespace jnamp
