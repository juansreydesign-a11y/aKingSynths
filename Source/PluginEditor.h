#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class VintageSynthCollectionAudioProcessorEditor final : public juce::AudioProcessorEditor
{
public:
    explicit VintageSynthCollectionAudioProcessorEditor(VintageSynthCollectionAudioProcessor&);
    ~VintageSynthCollectionAudioProcessorEditor() override = default;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    VintageSynthCollectionAudioProcessor& audioProcessor;
    juce::ComboBox engineSelector;
    juce::Label engineLabel;
    juce::ToggleButton dualLayerButton { "Dual Layer" };
    juce::Slider masterGain;
    juce::Label gainLabel;

    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> engineAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> layerAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> gainAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(VintageSynthCollectionAudioProcessorEditor)
};
