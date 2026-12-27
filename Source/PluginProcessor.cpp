#include "PluginProcessor.h"
#include "PluginEditor.h"

VintageSynthCollectionAudioProcessor::VintageSynthCollectionAudioProcessor()
    : AudioProcessor(BusesProperties().withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters(*this, nullptr, "PARAMETERS", createParameterLayout())
{
    for (int i = 0; i < 32; ++i)
        synthesiser.addVoice(new BasicSynthVoice());

    synthesiser.addSound(new BasicSynthSound());
}

juce::AudioProcessorValueTreeState::ParameterLayout
VintageSynthCollectionAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { "masterGain", 1 }, "Master Gain",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.7f));

    params.push_back(std::make_unique<juce::AudioParameterChoice>(
        juce::ParameterID { "engine", 1 }, "Engine",
        juce::StringArray { "Prophet", "CS-80", "DX7", "Juno", "Jupiter" }, 0));

    params.push_back(std::make_unique<juce::AudioParameterBool>(
        juce::ParameterID { "dualLayer", 1 }, "Dual Layer", true));

    return { params.begin(), params.end() };
}

void VintageSynthCollectionAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    synthesiser.setCurrentPlaybackSampleRate(sampleRate);
    juce::ignoreUnused(samplesPerBlock);
}

void VintageSynthCollectionAudioProcessor::releaseResources()
{
}

void VintageSynthCollectionAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer,
                                                          juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    buffer.clear();

    synthesiser.renderNextBlock(buffer, midiMessages, 0, buffer.getNumSamples());

    const auto gain = parameters.getRawParameterValue("masterGain")->load();
    buffer.applyGain(gain);
}

juce::AudioProcessorEditor* VintageSynthCollectionAudioProcessor::createEditor()
{
    return new VintageSynthCollectionAudioProcessorEditor(*this);
}

void VintageSynthCollectionAudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void VintageSynthCollectionAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data, sizeInBytes));
    if (xml != nullptr && xml->hasTagName(parameters.state.getType()))
        parameters.replaceState(juce::ValueTree::fromXml(*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new VintageSynthCollectionAudioProcessor();
}
