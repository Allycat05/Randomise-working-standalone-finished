#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

//==============================================================================

class StepButton : public juce::ToggleButton
{
public:
    StepButton() { setClickingTogglesState (true); }

    void paintButton (juce::Graphics& g,
                      bool /*shouldDrawButtonAsHighlighted*/,
                      bool /*shouldDrawButtonAsDown*/) override
    {
        auto area = getLocalBounds().toFloat();
        g.setColour (getToggleState() ? juce::Colours::black : juce::Colours::grey);
        g.fillRect (area);
    }
};

//==============================================================================

struct ButtonLookAndFeel : public juce::LookAndFeel_V4
{
    void drawButtonBackground (juce::Graphics& g, juce::Button& button,
                               const juce::Colour& backgroundColour,
                               bool shouldDrawButtonAsHighlighted,
                               bool shouldDrawButtonAsDown) override
    {
            auto bounds = button.getLocalBounds().toFloat();

                if (shouldDrawButtonAsDown) // Bolden button edges when pushed
                    bounds = bounds.reduced(2.0f);

                float alpha = shouldDrawButtonAsDown ? 0.3f // Highlight button when hovering/pushed
                             : (shouldDrawButtonAsHighlighted ? 0.2f : 0.1f);

                g.setColour(juce::Colours::white.withAlpha(alpha));
                g.fillRect(bounds);
        }
    };

//==============================================================================

class AcidSequencerAudioProcessorEditor  : public juce::AudioProcessorEditor,
                                           private juce::Timer
{
public:
    AcidSequencerAudioProcessorEditor (AcidSequencerAudioProcessor&);
    ~AcidSequencerAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    
    void timerCallback() override;
    AcidSequencerAudioProcessor& audioProcessor;
    juce::Image backgroundImage;
    
    //Waveform
    juce::ComboBox waveformMenu;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> waveformAttachment;
    
    //Rate
    juce::Slider rateSlider;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> rateAttachment;
    
    //Cutoff
    juce::OwnedArray<juce::Slider> cutoffSliders;
    juce::OwnedArray<juce::AudioProcessorValueTreeState::SliderAttachment> cutoffAttachments;
    
    //Distortion
    juce::OwnedArray<juce::Slider> distortionSliders;
    juce::OwnedArray<juce::AudioProcessorValueTreeState::SliderAttachment> distortionAttachments;
    
    //Portamento
    juce::OwnedArray<juce::Slider> portamentoSliders;
    juce::OwnedArray<juce::AudioProcessorValueTreeState::SliderAttachment> portamentoAttachments;
    
    //Resonance
    juce::OwnedArray<juce::Slider> resonanceSliders;
    juce::OwnedArray<juce::AudioProcessorValueTreeState::SliderAttachment> resonanceAttachments;
    
    //Delay
    juce::Slider delaySlider;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> delayAttachment;
    
    //Reverb
    juce::Slider reverbSlider;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> reverbAttachment;
    
    //Transpose
    juce::Slider transposeSlider;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> transposeAttachment;
    
    //Volume sliders
    juce::OwnedArray<juce::Slider> stepSliders;
    juce::OwnedArray<juce::AudioProcessorValueTreeState::SliderAttachment> stepAttachments;
    
    //Pitch sliders
    juce::OwnedArray<juce::Slider> pitchSliders;
    juce::OwnedArray<juce::AudioProcessorValueTreeState::SliderAttachment> pitchAttachments;
    
    //Clear
    juce::TextButton clearButton;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> clearAttachment;

    //Start/Stop
    juce::TextButton startstopButton;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> startstopAttachment;
    
    //Randomiser
    juce::TextButton randomiserButton;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> randomiserAttachment;
    
    //Save
    juce::TextButton saveButton;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> saveAttachment;
    
    //Presets
    juce::TextButton presetsButton;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> presetsAttachment;
    
    //Volume dial
    juce::Slider volumeSlider;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> volumeAttachment;
    
    //Step Logic
    StepButton stepButtons[8];
    juce::OwnedArray<juce::AudioProcessorValueTreeState::ButtonAttachment> stepButtonAttachments;
    
    //Look and feel
    ButtonLookAndFeel buttonLook;
    
    //Oscilloscope
    std::array<float, AcidSequencerAudioProcessor::scopeBufferSize> scopeData;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (AcidSequencerAudioProcessorEditor)
};

