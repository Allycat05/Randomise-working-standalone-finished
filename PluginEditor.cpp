#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================

AcidSequencerAudioProcessorEditor::AcidSequencerAudioProcessorEditor (AcidSequencerAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    
    //Background Image
    backgroundImage = juce::ImageCache::getFromMemory
    (
        BinaryData::Frame_2_png,
        BinaryData::Frame_2_pngSize
     );
    
    //Waveform
    waveformMenu.addItem("Sine", 1);
    waveformMenu.addItem("Square", 2);
    waveformMenu.addItem("Saw", 3);
    addAndMakeVisible(waveformMenu);

    waveformAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(
        audioProcessor.apvts, "waveform", waveformMenu);
    
    //Rate
    rateSlider.setSliderStyle(juce::Slider::Rotary);
    rateSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 0, 0);
    rateSlider.setColour(juce::Slider::thumbColourId, juce::Colours::black);
    addAndMakeVisible(rateSlider);

    rateAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.apvts, "rate", rateSlider);

    //Cutoff
    for (int i = 0; i < 8; ++i)
    {
        auto* slider = new juce::Slider();
        slider->setSliderStyle(juce::Slider::Rotary);
        slider->setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
        addAndMakeVisible(slider);
        cutoffSliders.add(slider);
    
        slider->setColour(juce::Slider::thumbColourId, juce::Colours::black);


        juce::String paramID = "cutoff" + juce::String(i/* + 1*/);
        cutoffAttachments.add(new juce::AudioProcessorValueTreeState::SliderAttachment(
            audioProcessor.apvts, paramID, *slider));
    }

    //Resonance
    for (int i = 0; i < 8; ++i)
    {
        auto* slider = new juce::Slider();
        slider->setSliderStyle(juce::Slider::Rotary);
        slider->setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
        addAndMakeVisible(slider);
        resonanceSliders.add(slider);
        
        slider->setColour(juce::Slider::thumbColourId, juce::Colours::black);

        juce::String paramID = "resonance" + juce::String(i/* + 1*/);
        resonanceAttachments.add(new juce::AudioProcessorValueTreeState::SliderAttachment(
            audioProcessor.apvts, paramID, *slider));
    }
    
    //Portamento
    for (int i = 0; i < 8; ++i)
    {
        auto* slider = new juce::Slider();
        slider->setSliderStyle(juce::Slider::Rotary);
        slider->setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
        addAndMakeVisible(slider);
        portamentoSliders.add(slider);
        
        slider->setColour(juce::Slider::thumbColourId, juce::Colours::black);
        
        juce::String paramID = "portamento" + juce::String(i/* + 1*/);
        portamentoAttachments.add(new juce::AudioProcessorValueTreeState::SliderAttachment(
            audioProcessor.apvts, paramID, *slider));
    }
    
    //Distortion
    for (int i = 0; i < 8; ++i)
    {
        auto* slider = new juce::Slider();
        slider->setSliderStyle(juce::Slider::Rotary);
        slider->setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
        addAndMakeVisible(slider);
        distortionSliders.add(slider);
        
        slider->setColour(juce::Slider::thumbColourId, juce::Colours::black);

        juce::String paramID = "distortion" + juce::String(i/* + 1*/);
        distortionAttachments.add(new juce::AudioProcessorValueTreeState::SliderAttachment(
            audioProcessor.apvts, paramID, *slider));
    }
    
    //Delay
    delaySlider.setSliderStyle(juce::Slider::Rotary);
    delaySlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 0, 0);
    delaySlider.setColour(juce::Slider::thumbColourId, juce::Colours::black);
    addAndMakeVisible(delaySlider);

    delayAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.apvts, "delay", delaySlider);
    
    //Transpose
    transposeSlider.setSliderStyle(juce::Slider::Rotary);
    transposeSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 0, 0);
    transposeSlider.setColour(juce::Slider::thumbColourId, juce::Colours::black);
    addAndMakeVisible(transposeSlider);

    transposeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.apvts, "transpose", transposeSlider);
    
    //Reverb
    reverbSlider.setSliderStyle(juce::Slider::Rotary);
    reverbSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 0, 0);
    reverbSlider.setColour(juce::Slider::thumbColourId, juce::Colours::black);
    addAndMakeVisible(reverbSlider);

    reverbAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.apvts, "reverb", reverbSlider);

    // Volume sliders
    for (int i = 0; i < 8; ++i)
    {
        auto* slider = new juce::Slider();
        slider->setSliderStyle(juce::Slider::LinearBarVertical);
        slider->setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
        addAndMakeVisible(slider);
        stepSliders.add(slider);

        juce::String paramID = "stepVolume" + juce::String(i/* + 1*/);
        stepAttachments.add(new juce::AudioProcessorValueTreeState::SliderAttachment(
            audioProcessor.apvts, paramID, *slider));
    }
    
    // Pitch sliders
    for (int i = 0; i < 8; ++i)
    {
        auto* slider = new juce::Slider();
        slider->setSliderStyle(juce::Slider::LinearBarVertical);
        slider->setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
        addAndMakeVisible(slider);
        pitchSliders.add(slider);
        
        juce::String paramID = "stepPitch" + juce::String(i);
        pitchAttachments.add(new juce::AudioProcessorValueTreeState::SliderAttachment(
            audioProcessor.apvts, paramID, *slider));

    }

    // Step buttons
    for (int i = 0; i < 8; ++i)
    {
        juce::String paramID = "stepOn" + juce::String(i);
        stepButtonAttachments.add(new juce::AudioProcessorValueTreeState::ButtonAttachment(
        audioProcessor.apvts, paramID, stepButtons[i]));
        addAndMakeVisible(stepButtons[i]);
    }

    // Clear
    addAndMakeVisible(clearButton);
    clearButton.setButtonText("Clear");
    clearButton.setColour(juce::TextButton::buttonColourId, juce::Colours::transparentBlack);
    clearButton.setColour(juce::TextButton::textColourOffId, juce::Colours::transparentBlack);
    clearButton.setColour(juce::TextButton::buttonOnColourId, juce::Colours::transparentBlack);
    clearButton.setLookAndFeel(&buttonLook);
    
    clearButton.onClick = [this]()
    {
        audioProcessor.clearSequence();
    };

    // Start/Stop
    addAndMakeVisible(startstopButton);
    startstopButton.setButtonText(" "); //Transparent for background UI text
    startstopButton.setClickingTogglesState(true);
    startstopButton.setColour(juce::TextButton::buttonColourId, juce::Colours::transparentBlack);
    startstopButton.setColour(juce::TextButton::textColourOffId, juce::Colours::transparentBlack);
    startstopButton.setColour(juce::TextButton::buttonOnColourId, juce::Colours::transparentBlack);
    startstopButton.setLookAndFeel(&buttonLook);

    startstopAttachment = std::make_unique<
    juce::AudioProcessorValueTreeState::ButtonAttachment>(
    audioProcessor.apvts, "startstop", startstopButton);

    // Randomiser
    addAndMakeVisible(randomiserButton);
    randomiserButton.setButtonText("Randomiser");
    randomiserButton.setColour(juce::TextButton::buttonColourId, juce::Colours::transparentBlack);
    randomiserButton.setColour(juce::TextButton::textColourOffId, juce::Colours::transparentBlack);
    randomiserButton.setColour(juce::TextButton::buttonOnColourId, juce::Colours::transparentBlack);
    randomiserButton.setLookAndFeel(&buttonLook);
    
    randomiserButton.onClick = [this]()
    {
        audioProcessor.randomiseSequence();
    };

    // Save
    addAndMakeVisible(saveButton);
    saveButton.setButtonText("Save");
    saveButton.setColour(juce::TextButton::buttonColourId, juce::Colours::transparentBlack);
    saveButton.setColour(juce::TextButton::textColourOffId, juce::Colours::transparentBlack);
    saveButton.setColour(juce::TextButton::buttonOnColourId, juce::Colours::transparentBlack);
    saveButton.setLookAndFeel(&buttonLook);
    
    saveButton.onClick = [this]()
    {
        auto* w = new juce::AlertWindow(
            "Save Preset", "Enter preset name:", juce::AlertWindow::NoIcon);

        w->addTextEditor("name", "Preset 1");
        w->addButton("Save", 1);
        w->addButton("Cancel", 0);

        w->enterModalState(true,
            juce::ModalCallbackFunction::create([this, w](int result)
            {
                if (result == 1)
                {
                    auto name = w->getTextEditor("name")->getText().trim();
                    if (name.isNotEmpty())
                        audioProcessor.saveSequence(name);
                }
                delete w;
            }),
            true);
    };
    
    //Presets
    addAndMakeVisible(presetsButton);
    presetsButton.setButtonText("Presets");
    presetsButton.setColour(juce::TextButton::buttonColourId, juce::Colours::transparentBlack);
    presetsButton.setColour(juce::TextButton::textColourOffId, juce::Colours::transparentBlack);
    presetsButton.setColour(juce::TextButton::buttonOnColourId, juce::Colours::transparentBlack);
    presetsButton.setLookAndFeel(&buttonLook);
    
    presetsButton.onClick = [this]()
    {
        juce::PopupMenu menu;

        if (audioProcessor.presets.empty())
        {
            menu.addItem(1, "No Presets", false);
        }
        else
        {
            int id = 1;
            for (auto& p : audioProcessor.presets)
            {
                menu.addItem(id, p.first);
                id++;
            }
        }

        menu.showMenuAsync(juce::PopupMenu::Options(),
            [this](int result)
            {
                if (result > 0 && !audioProcessor.presets.empty())
                {
                    auto it = audioProcessor.presets.begin();
                    std::advance(it, result - 1);

                    audioProcessor.loadSequence(it->first);
                }
            });
    };
    
    //Volume dial
    volumeSlider.setSliderStyle(juce::Slider::Rotary);
    volumeSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 0, 0);
    volumeSlider.setColour(juce::Slider::thumbColourId, juce::Colours::black);
    addAndMakeVisible(volumeSlider);

    volumeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.apvts, "masterVolume", volumeSlider);

    setSize (1200, 700);
    
    //Oscilloscope
    startTimerHz(60);
}

AcidSequencerAudioProcessorEditor::~AcidSequencerAudioProcessorEditor()
{
    clearButton.setLookAndFeel(nullptr);
    startstopButton.setLookAndFeel(nullptr);
    randomiserButton.setLookAndFeel(nullptr);
    saveButton.setLookAndFeel(nullptr);
    presetsButton.setLookAndFeel(nullptr);
}

//==============================================================================
void AcidSequencerAudioProcessorEditor::paint (juce::Graphics& g)
{
    // Background
        if (backgroundImage.isValid())
            g.drawImage(backgroundImage, getLocalBounds().toFloat());
        else
            g.fillAll(juce::Colours::black);

        // Oscilloscope
        juce::Rectangle<float> scopeArea(802.0f, 166.0f, 360.0f, 200.0f);

        g.setColour(juce::Colours::black);
        g.fillRect(scopeArea);

        g.setColour(juce::Colours::lime);

        juce::Path waveform;

        float center = scopeArea.getCentreY();
        float width = scopeArea.getWidth();

        waveform.startNewSubPath(scopeArea.getX(), center);

        for (size_t i = 0; i < scopeData.size(); ++i)
        {
            float x = scopeArea.getX() + (float)i / (float)scopeData.size() * width;
            float y = center - scopeData[i] * (scopeArea.getHeight() * 0.5f);

            waveform.lineTo(x, y);
        }

        g.strokePath(waveform, juce::PathStrokeType(2.0f));
    }

//==============================================================================

void AcidSequencerAudioProcessorEditor::timerCallback()
{
    auto& proc = audioProcessor;

    int writePos = proc.scopeWritePos;

    for (int i = 0; i < proc.scopeBufferSize; ++i)
    {
        int index = (writePos + i) % proc.scopeBufferSize;
        scopeData[i] = proc.scopeBuffer[index];
    }

    repaint();
}

//==============================================================================

void AcidSequencerAudioProcessorEditor::resized()
{

    // =============================
    // ===== TOP SECTION ===========
    // =============================

    // Waveform and Rate
    waveformMenu.setBounds(15, 40, 80, 25);
    rateSlider.setBounds(100, 10, 60, 80);

    // =============================
    // ===== FILTER / DRIVE ROW ====
    // =============================

    // Cutoff
    int cutoffButtonSize = 60;
    int cutoffSpacing = 20;

    int cutoffStartX = 100;
    int cutoffY = 120;

    for (int i = 0; i < cutoffSliders.size(); ++i)
    {
        int sliderX = cutoffStartX + i * (cutoffButtonSize + cutoffSpacing);
        cutoffSliders[i]->setBounds(sliderX, cutoffY, cutoffButtonSize, cutoffButtonSize);
    }
    
    //Resonance
    int resonanceButtonSize = 60;
    int resonanceSpacing = 20;

    int resonanceStartX = 100;
    int resonanceY = 200;

    for (int i = 0; i < resonanceSliders.size(); ++i)
    {
        int sliderX = resonanceStartX + i * (resonanceButtonSize + resonanceSpacing);
        resonanceSliders[i]->setBounds(sliderX, resonanceY, resonanceButtonSize, resonanceButtonSize);
    }
    
    //Portamento
    int portamentoButtonSize = 60;
    int portamentoSpacing = 20;

    int portamentoStartX = 100;
    int portamentoY = 280;

    for (int i = 0; i < portamentoSliders.size(); ++i)
    {
        int sliderX = portamentoStartX + i * (portamentoButtonSize + portamentoSpacing);
        portamentoSliders[i]->setBounds(sliderX, portamentoY, portamentoButtonSize, portamentoButtonSize);
    }
    
    //Distortion
    int distortionButtonSize = 60;
    int distortionSpacing = 20;
    
    int distortionStartX =100;
    int distortionY = 360;

    for (int i = 0; i < distortionSliders.size(); ++i)
    {
        int sliderX = distortionStartX + i * (distortionButtonSize + distortionSpacing);
        distortionSliders[i]->setBounds(sliderX, distortionY, distortionButtonSize, distortionButtonSize);
    }

    // =============================
    // ===== VOLUME + PITCH ROW ====
    // =============================

        int stepButtonSize = 60;
        int stepSpacing    = 20;
        int stepStartX     = 100;

        int stepButtonY    = 600;
        int sliderHeight   = 160;
        int sliderWidth    = stepButtonSize / 2;
        int sliderY        = stepButtonY - sliderHeight - 10;

        for (int i = 0; i < 8; ++i)
        {
            int baseX = stepStartX + i * (stepButtonSize + stepSpacing);

            // Volume slider
            stepSliders[i]->setBounds(baseX, sliderY, sliderWidth, sliderHeight);

            // Pitch slider
            pitchSliders[i]->setBounds(baseX + sliderWidth, sliderY, sliderWidth, sliderHeight);

            // Step buttons
            stepButtons[i].setBounds(baseX, stepButtonY, stepButtonSize, stepButtonSize);
        }

    // =============================
    // ===== RIGHT SECTION =========
    // =============================

    // Single effects
    transposeSlider.setBounds(859, 410, 60, 80);
    delaySlider.setBounds(949, 410, 60, 80);
    reverbSlider.setBounds(1036, 410, 60, 80);
    
    //Control buttons
    clearButton.setBounds(805, 549, 106, 45);
    startstopButton.setBounds(805, 615, 106, 45);
    randomiserButton.setBounds(931, 549, 106, 45);
    saveButton.setBounds(931, 615, 106, 45);
    
    //Presets button
    presetsButton.setBounds(792, 141, 70, 25);
 
    // Master Volume
    volumeSlider.setBounds(1073, 548, 100, 80);

}
