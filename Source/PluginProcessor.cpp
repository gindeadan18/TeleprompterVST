#include "PluginProcessor.h"
#include "PluginEditor.h"

TeleprompterProcessor::TeleprompterProcessor()
    : AudioProcessor (BusesProperties()
                          .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                          .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "STATE", createLayout())
{
}

juce::AudioProcessorValueTreeState::ParameterLayout TeleprompterProcessor::createLayout()
{
    using namespace juce;
    AudioProcessorValueTreeState::ParameterLayout layout;

    // Velocidad en lineas por minuto
    layout.add (std::make_unique<AudioParameterFloat> (ParameterID { "speed", 1 }, "Velocidad",
                                                       NormalisableRange<float> (5.0f, 200.0f, 1.0f), 45.0f));
    layout.add (std::make_unique<AudioParameterFloat> (ParameterID { "fontSize", 1 }, "Tamano letra",
                                                       NormalisableRange<float> (20.0f, 140.0f, 1.0f), 56.0f));
    layout.add (std::make_unique<AudioParameterBool> (ParameterID { "highlight", 1 }, "Resaltar linea", true));
    return layout;
}

bool TeleprompterProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    return ! layouts.getMainOutputChannelSet().isDisabled()
        && layouts.getMainOutputChannelSet() == layouts.getMainInputChannelSet();
}

juce::String TeleprompterProcessor::getScript() const
{
    return apvts.state.getProperty ("script").toString();
}

void TeleprompterProcessor::setScript (const juce::String& text)
{
    apvts.state.setProperty ("script", text, nullptr);
    updateHostDisplay (ChangeDetails().withNonParameterStateChanged (true));
}

void TeleprompterProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    if (auto xml = state.createXml())
        copyXmlToBinary (*xml, destData);
}

void TeleprompterProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary (data, sizeInBytes))
        if (xml->hasTagName (apvts.state.getType()))
            apvts.replaceState (juce::ValueTree::fromXml (*xml));
}

juce::AudioProcessorEditor* TeleprompterProcessor::createEditor()
{
    return new TeleprompterEditor (*this);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new TeleprompterProcessor();
}
