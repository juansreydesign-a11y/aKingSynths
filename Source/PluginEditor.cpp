#include "PluginEditor.h"

VintageSynthCollectionAudioProcessorEditor::VintageSynthCollectionAudioProcessorEditor(
    VintageSynthCollectionAudioProcessor& p)
    : AudioProcessorEditor(&p), audioProcessor(p)
{
    setSize(620, 360);

    engineLabel.setText("SYNTH ENGINE", juce::dontSendNotification);
    engineLabel.setJustificationType(juce::Justification::centredLeft);
    addAndMakeVisible(engineLabel);

    engineSelector.addItemList(
        { "Prophet Engine", "CS-80 Engine", "DX7 Engine", "Juno Engine", "Jupiter Engine" }, 1);
    addAndMakeVisible(engineSelector);
    engineAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(
        audioProcessor.parameters, "engine", engineSelector);

    addAndMakeVisible(dualLayerButton);
    layerAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
        audioProcessor.parameters, "dualLayer", dualLayerButton);

    gainLabel.setText("MASTER GAIN", juce::dontSendNotification);
    gainLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(gainLabel);

    masterGain.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    masterGain.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 90, 22);
    masterGain.setRange(0.0, 1.0, 0.001);
    addAndMakeVisible(masterGain);
    gainAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.parameters, "masterGain", masterGain);
}

void VintageSynthCollectionAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour::fromRGB(24, 27, 32));
    g.setColour(juce::Colour::fromRGB(225, 190, 125));
    g.setFont(juce::Font(juce::FontOptions(25.0f, juce::Font::bold)));
    g.drawText("VINTAGE SYNTH COLLECTION", 24, 18, getWidth() - 48, 38,
               juce::Justification::centredLeft);

    g.setColour(juce::Colours::white.withAlpha(0.65f));
    g.setFont(juce::Font(juce::FontOptions(12.0f)));
    g.drawText("Phase 1 foundation build — audio/MIDI scaffold", 26, 58,
               getWidth() - 52, 22, juce::Justification::centredLeft);

    g.setColour(juce::Colour::fromRGB(55, 60, 68));
    g.drawRoundedRectangle(18.0f, 94.0f, static_cast<float>(getWidth() - 36),
                           static_cast<float>(getHeight() - 112), 12.0f, 1.0f);
}

void VintageSynthCollectionAudioProcessorEditor::resized()
{
    engineLabel.setBounds(42, 112, 160, 24);
    engineSelector.setBounds(42, 140, 240, 34);
    dualLayerButton.setBounds(42, 198, 180, 28);
    gainLabel.setBounds(360, 116, 150, 24);
    masterGain.setBounds(350, 142, 170, 150);
}
