#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"
class R2RAutoPunchCompressorAudioProcessorEditor final : public juce::AudioProcessorEditor, private juce::Timer
{
public:
 explicit R2RAutoPunchCompressorAudioProcessorEditor(R2RAutoPunchCompressorAudioProcessor&);
 ~R2RAutoPunchCompressorAudioProcessorEditor() override=default;
 void paint(juce::Graphics&) override; void resized() override;
private:
 void timerCallback() override;
 using Attachment=juce::AudioProcessorValueTreeState::SliderAttachment;
 R2RAutoPunchCompressorAudioProcessor& processor;
 juce::Slider amount,punch,speed,mix,output,ceiling;
 juce::Label title,subtitle; juce::Label* labels[6]{};
 std::unique_ptr<Attachment> attachments[6];
 juce::String names[6]{"AUTO AMOUNT","KICK PUNCH","RELEASE SPEED","MIX","OUTPUT","CEILING"};
 JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(R2RAutoPunchCompressorAudioProcessorEditor)
};