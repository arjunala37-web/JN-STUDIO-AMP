#pragma once

#include <juce_audio_utils/juce_audio_utils.h>
#include "PluginProcessor.h"
#include "UI/JNLookAndFeel.h"
#include "UI/Widgets.h"
#include "DSP/PitchDetector.h"

//==============================================================================
// Halaman bergaya kepala amp: rangka, handle, grille bercahaya, dan plat kontrol
class ChassisPage : public juce::Component
{
public:
    explicit ChassisPage (float grilleHeight);
    void paint (juce::Graphics&) override;

protected:
    virtual void paintGrilleContent (juce::Graphics&, juce::Rectangle<float> grille) = 0;
    virtual void paintPlateContent (juce::Graphics&, juce::Rectangle<float>) {}
    juce::Rectangle<int> getBodyArea() const;
    juce::Rectangle<int> getGrilleArea() const;
    juce::Rectangle<int> getPlateArea() const;

    float grilleH;
};

//==============================================================================
class AmpPage : public ChassisPage
{
public:
    AmpPage (JNStudioAmpProcessor&);
    void resized() override;

private:
    void paintGrilleContent (juce::Graphics&, juce::Rectangle<float>) override;
    void paintPlateContent (juce::Graphics&, juce::Rectangle<float>) override;

    juce::ComboBox ampType;
    std::unique_ptr<jnui::APVTS::ComboBoxAttachment> ampTypeAtt;
    juce::OwnedArray<jnui::LabeledKnob> knobs;
    jnui::ToggleSwitch ampSwitch;
    std::unique_ptr<jnui::APVTS::ButtonAttachment> ampSwitchAtt;
};

//==============================================================================
class ModulePage : public ChassisPage
{
public:
    struct Item
    {
        enum Kind { knob, fader, combo, custom } kind;
        juce::String id, label, minText = "0", maxText = "10";
        juce::Component* customComponent = nullptr;
        int customWidth = 0;
    };
    struct Section
    {
        juce::String title, powerId;
        std::vector<Item> items;
    };

    ModulePage (JNStudioAmpProcessor&, const juce::String& title, const juce::String& subtitle,
                jnui::Icon icon, std::vector<Section> sections);
    void resized() override;

private:
    void paintGrilleContent (juce::Graphics&, juce::Rectangle<float>) override;
    void paintPlateContent (juce::Graphics&, juce::Rectangle<float>) override;

    struct SectionUI
    {
        Section def;
        std::unique_ptr<jnui::ToggleSwitch> power;
        std::unique_ptr<jnui::APVTS::ButtonAttachment> powerAtt;
        std::vector<juce::Component*> comps;
        juce::Rectangle<int> area;
        int width = 0;
    };

    JNStudioAmpProcessor& processor;
    juce::String title, subtitle;
    jnui::Icon icon;
    std::vector<SectionUI> sections;
    juce::OwnedArray<juce::Component> owned;
};

//==============================================================================
class IRLoaderPanel : public juce::Component, private juce::Timer
{
public:
    explicit IRLoaderPanel (JNStudioAmpProcessor&);
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override { repaint(); }
    JNStudioAmpProcessor& processor;
    juce::TextButton loadButton { "LOAD IR (.wav)" }, clearButton { "HAPUS IR" };
    std::unique_ptr<juce::FileChooser> chooser;
};

//==============================================================================
// Tuner kromatik: aktif selama halaman ini terlihat
class TunerPage : public ChassisPage, private juce::Timer
{
public:
    explicit TunerPage (JNStudioAmpProcessor&);
    ~TunerPage() override;
    void resized() override;
    void visibilityChanged() override;

private:
    void paintGrilleContent (juce::Graphics&, juce::Rectangle<float>) override;
    void paintPlateContent (juce::Graphics&, juce::Rectangle<float>) override;
    void timerCallback() override;
    void setReference (float hz);

    JNStudioAmpProcessor& processor;
    jnamp::PitchDetector detector;
    std::vector<float> samples;
    std::vector<float> history;
    jnui::ToggleSwitch muteSwitch;
    jnui::IconButton refDown { jnui::Icon::prev, "Turunkan referensi A4" },
                     refUp   { jnui::Icon::next, "Naikkan referensi A4" };

    int   noteMidi = -1;
    float cents = 0.0f, frequency = 0.0f;
    juce::uint32 lastValidMs = 0;
    bool  hasSignal = false;
};

//==============================================================================
// Seluruh tampilan pada ukuran dasar 1240 x 662 (diskalakan oleh editor)
class MainView : public juce::Component
{
public:
    static constexpr int baseWidth = 1240, baseHeight = 662;

    explicit MainView (JNStudioAmpProcessor&);
    ~MainView() override;

    void paint (juce::Graphics&) override;
    void resized() override;
    void mouseUp (const juce::MouseEvent&) override;
    void tick();

private:
    enum PageId { amp, cabinet, pedals, irLoader, eq, compressor, reverb, delay, modulation, tuner, numPages };
    void showPage (int page);
    void showPresetMenu();
    void showSaveDialog();
    void showDeleteDialog();
    void showSettingsMenu();
    void showMidiInfo();

    JNStudioAmpProcessor& processor;
    jnui::LookAndFeel lnf;
    juce::TooltipWindow tooltips { this, 700 };

    // Header
    jnui::IconButton prevPreset { jnui::Icon::prev, "Preset sebelumnya" },
                     nextPreset { jnui::Icon::next, "Preset berikutnya" },
                     saveButton { jnui::Icon::save, "Simpan preset" },
                     deleteButton { jnui::Icon::trash, "Hapus preset user" },
                     undoButton { jnui::Icon::undo, "Undo" },
                     redoButton { jnui::Icon::redo, "Redo" },
                     settingsButton { jnui::Icon::gear, "Pengaturan" },
                     powerButton { jnui::Icon::power, "Power (bypass plugin)" };
    jnui::PresetSelector presetSelector;
    jnui::LetterButton abA { "A", "Setelan A (klik untuk pindah)" }, abB { "B", "Setelan B (klik untuk pindah)" };
    jnui::IconButton abCopy { jnui::Icon::copy, "Salin setelan aktif ke slot lainnya" };
    std::unique_ptr<juce::ParameterAttachment> bypassAtt;

    // Sidebar + halaman
    juce::OwnedArray<jnui::SidebarButton> sideButtons;
    juce::OwnedArray<juce::Component> pages;
    int currentPage = 0;
    std::unique_ptr<IRLoaderPanel> irPanel;

    // Pedalboard
    juce::OwnedArray<jnui::Pedal> pedalComps;
    std::vector<int> pedalPage;
    juce::Rectangle<float> boardCabArea;
    float lastPedalHash = -1.0f;

    // Panel kabinet bawah
    jnui::IconButton cabPrev { jnui::Icon::arrowLeft, "Ganti kabinet" };
    juce::ComboBox cabCombo, mic1Combo, mic2Combo;
    std::unique_ptr<jnui::APVTS::ComboBoxAttachment> cabAtt, mic1Att, mic2Att;
    std::unique_ptr<jnui::LabeledKnob> mixKnob, roomKnob, outputKnob;
    jnui::OutputMeter meter;
    float lastOutputDb = 1000.0f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MainView)
};

//==============================================================================
class JNStudioAmpEditor : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit JNStudioAmpEditor (JNStudioAmpProcessor&);
    void resized() override;
    void paint (juce::Graphics& g) override { g.fillAll (jnui::Colours::bg); }

private:
    void timerCallback() override;

    JNStudioAmpProcessor& processor;
    MainView view;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (JNStudioAmpEditor)
};
