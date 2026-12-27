#pragma once
#include <JuceHeader.h>

class BasicSynthSound final : public juce::SynthesiserSound
{
public:
    bool appliesToNote(int) override { return true; }
    bool appliesToChannel(int) override { return true; }
};

class BasicSynthVoice final : public juce::SynthesiserVoice
{
public:
    bool canPlaySound(juce::SynthesiserSound* sound) override
    {
        return dynamic_cast<BasicSynthSound*>(sound) != nullptr;
    }

    void startNote(int midiNoteNumber, float velocity,
                   juce::SynthesiserSound*, int) override
    {
        currentLevel = velocity;
        tailOff = 0.0;
        currentAngle = 0.0;
        const auto frequency = juce::MidiMessage::getMidiNoteInHertz(midiNoteNumber);
        angleDelta = frequency * juce::MathConstants<double>::twoPi / getSampleRate();
    }

    void stopNote(float, bool allowTailOff) override
    {
        if (allowTailOff)
        {
            if (tailOff == 0.0)
                tailOff = 1.0;
        }
        else
        {
            clearCurrentNote();
            angleDelta = 0.0;
        }
    }

    void pitchWheelMoved(int) override {}
    void controllerMoved(int, int) override {}

    void renderNextBlock(juce::AudioBuffer<float>& outputBuffer,
                         int startSample, int numSamples) override
    {
        if (angleDelta == 0.0)
            return;

        if (tailOff > 0.0)
        {
            while (--numSamples >= 0)
            {
                const auto sample = static_cast<float>(
                    std::sin(currentAngle) * currentLevel * tailOff);
                for (int channel = 0; channel < outputBuffer.getNumChannels(); ++channel)
                    outputBuffer.addSample(channel, startSample, sample);

                currentAngle += angleDelta;
                ++startSample;
                tailOff *= 0.995;

                if (tailOff < 0.005)
                {
                    clearCurrentNote();
                    angleDelta = 0.0;
                    break;
                }
            }
        }
        else
        {
            while (--numSamples >= 0)
            {
                const auto sample = static_cast<float>(std::sin(currentAngle) * currentLevel * 0.15);
                for (int channel = 0; channel < outputBuffer.getNumChannels(); ++channel)
                    outputBuffer.addSample(channel, startSample, sample);

                currentAngle += angleDelta;
                ++startSample;
            }
        }
    }

private:
    double currentAngle = 0.0;
    double angleDelta = 0.0;
    double currentLevel = 0.0;
    double tailOff = 0.0;
};
