#pragma once
#include <JuceHeader.h>
#include <array>
#include <memory>
class R2RAutoPunchCompressorAudioProcessor final : public juce::AudioProcessor
{
public:
    static constexpr int waveformSize = 512;
    R2RAutoPunchCompressorAudioProcessor();
    ~R2RAutoPunchCompressorAudioProcessor() override = default;
    void prepareToPlay(double, int) override;
    void releaseResources() override;
    bool isBusesLayoutSupported(const BusesLayout&) const override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}
    void getStateInformation(juce::MemoryBlock&) override;
    void setStateInformation(const void*, int) override;
    juce::AudioProcessorValueTreeState parameters;
    float getGainReductionDb() const noexcept { return grDb.load(); }
    float getInputPeakDb() const noexcept { return inPeakDb.load(); }
    float getOutputPeakDb() const noexcept { return outPeakDb.load(); }
    float getInputTruePeakDb() const noexcept { return inTruePeakDb.load(); }
    float getOutputTruePeakDb() const noexcept { return outTruePeakDb.load(); }
    float getInputRmsDb() const noexcept { return inRmsDb.load(); }
    float getOutputRmsDb() const noexcept { return outRmsDb.load(); }
    float getWaveformMin(int i) const noexcept { const int w=writePos.load(std::memory_order_acquire); return waveMin[(w+1+i)%waveformSize].load(); }
    float getWaveformMax(int i) const noexcept { const int w=writePos.load(std::memory_order_acquire); return waveMax[(w+1+i)%waveformSize].load(); }
private:
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
    std::atomic<float> grDb{0}, inPeakDb{-100}, outPeakDb{-100}, inTruePeakDb{-100}, outTruePeakDb{-100}, inRmsDb{-100}, outRmsDb{-100};
    std::array<std::atomic<float>, waveformSize> waveMin{}, waveMax{};
    std::atomic<int> writePos{0};
    float envelope=0, autoThresholdDb=-18, inPeakHold=0, outPeakHold=0, inRmsSmooth=0, outRmsSmooth=0;
    float bucketMin=0, bucketMax=0;
    double sampleRate=44100;
    int decimator=0, maxBlockSize=0;
    juce::AudioBuffer<float> inputMeterBuffer, outputMeterBuffer;
    std::unique_ptr<juce::dsp::Oversampling<float>> inputTruePeakOversampler, outputTruePeakOversampler;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(R2RAutoPunchCompressorAudioProcessor)
};