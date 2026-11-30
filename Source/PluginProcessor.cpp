#include "PluginProcessor.h"
#include "PluginEditor.h"
R2RAutoPunchCompressorAudioProcessor::R2RAutoPunchCompressorAudioProcessor()
 : AudioProcessor(BusesProperties().withInput("Input",juce::AudioChannelSet::stereo(),true).withOutput("Output",juce::AudioChannelSet::stereo(),true)),
   parameters(*this,nullptr,"PARAMETERS",createParameterLayout())
{ for(auto& x:waveMin)x.store(0); for(auto& x:waveMax)x.store(0); }
juce::AudioProcessorValueTreeState::ParameterLayout R2RAutoPunchCompressorAudioProcessor::createParameterLayout()
{
 using P=juce::AudioParameterFloat; juce::AudioProcessorValueTreeState::ParameterLayout p;
 p.add(std::make_unique<P>("amount","Auto Amount",juce::NormalisableRange<float>(0,100,0.1f),45));
 p.add(std::make_unique<P>("punch","Kick Punch",juce::NormalisableRange<float>(0,100,0.1f),65));
 p.add(std::make_unique<P>("speed","Release Speed",juce::NormalisableRange<float>(0,100,0.1f),50));
 p.add(std::make_unique<P>("mix","Mix",juce::NormalisableRange<float>(0,100,0.1f),100));
 p.add(std::make_unique<P>("output","Output",juce::NormalisableRange<float>(-12,12,0.1f),0));
 p.add(std::make_unique<P>("ceiling","Ceiling",juce::NormalisableRange<float>(-12,0,0.1f),-0.3f)); return p;
}
void R2RAutoPunchCompressorAudioProcessor::prepareToPlay(double sr,int)
{ sampleRate=sr; envelope=0; autoThresholdDb=-18; inPeakHold=outPeakHold=inRmsSmooth=outRmsSmooth=0; decimator=0; bucketMin=bucketMax=0; writePos.store(0); grDb.store(0); }
void R2RAutoPunchCompressorAudioProcessor::releaseResources(){}
bool R2RAutoPunchCompressorAudioProcessor::isBusesLayoutSupported(const BusesLayout& l) const
{ const auto i=l.getMainInputChannelSet(),o=l.getMainOutputChannelSet(); return i==o&&(i==juce::AudioChannelSet::mono()||i==juce::AudioChannelSet::stereo()); }
void R2RAutoPunchCompressorAudioProcessor::processBlock(juce::AudioBuffer<float>& b,juce::MidiBuffer&)
{
 juce::ScopedNoDenormals noDenormals; const int chs=getTotalNumInputChannels(), n=b.getNumSamples();
 for(int c=getTotalNumOutputChannels();c<b.getNumChannels();++c)b.clear(c,0,n);
 const float amount=parameters.getRawParameterValue("amount")->load()/100, punch=parameters.getRawParameterValue("punch")->load()/100;
 const float speed=parameters.getRawParameterValue("speed")->load()/100, wet=parameters.getRawParameterValue("mix")->load()/100;
 const float out=juce::Decibels::decibelsToGain(parameters.getRawParameterValue("output")->load());
 const float ceiling=juce::Decibels::decibelsToGain(parameters.getRawParameterValue("ceiling")->load());
 const float atk=std::exp(-1.0f/(float(sampleRate)*(0.5f+(1-speed)*24.5f)*0.001f));
 const float rel=std::exp(-1.0f/(float(sampleRate)*(45+speed*255)*0.001f));
 const float ratio=1+amount*5, punchBlend=0.15f+punch*0.75f;
 float gr=0, ip=0, op=0; double isq=0,osq=0;
 for(int i=0;i<n;++i){
  float det=0; for(int c=0;c<chs;++c)det=juce::jmax(det,std::abs(b.getSample(c,i)));
  ip=juce::jmax(ip,det); for(int c=0;c<chs;++c){float x=b.getSample(c,i);isq+=double(x)*x;}
  const float coeff=det>envelope?atk:rel; envelope=coeff*envelope+(1-coeff)*det;
  const float envDb=juce::Decibels::gainToDecibels(envelope+1e-8f);
  autoThresholdDb+=(juce::jlimit(-30.0f,-8.0f,envDb-10)-autoThresholdDb)/float(sampleRate*2.5);
  const float over=juce::jmax(0.0f,envDb-(autoThresholdDb-amount*7));
  const float comp=over-over/ratio, reduction=juce::Decibels::decibelsToGain(-comp); gr=juce::jmax(gr,comp);
  const float trans=juce::jlimit(0.0f,1.0f,(det-envelope*0.72f)*5);
  const float transGain=1-trans*punchBlend*(1-reduction);
  const float gain=(reduction*(1-punchBlend*0.22f)+transGain*punchBlend*0.22f)*out;
  float mono=0;
  for(int c=0;c<chs;++c){const float dry=b.getSample(c,i); float y=dry+(dry*gain-dry)*wet;
   y=ceiling*std::tanh(y/juce::jmax(0.001f,ceiling)); b.setSample(c,i,y); mono+=y; op=juce::jmax(op,std::abs(y)); osq+=double(y)*y;}
  mono/=float(juce::jmax(1,chs)); if(decimator==0){bucketMin=bucketMax=mono;}else{bucketMin=juce::jmin(bucketMin,mono);bucketMax=juce::jmax(bucketMax,mono);}
  if(++decimator>=8){decimator=0;int next=(writePos.load(std::memory_order_relaxed)+1)%waveformSize;
   waveMin[next].store(bucketMin); waveMax[next].store(bucketMax); writePos.store(next,std::memory_order_release); bucketMin=bucketMax=0;}
 }
 const float ir=n?float(std::sqrt(isq/double(n*chs))):0,orr=n?float(std::sqrt(osq/double(n*chs))):0;
 const float a=std::exp(-float(n)/float(sampleRate*0.010)),r=std::exp(-float(n)/float(sampleRate*0.300));
 inPeakHold=ip>inPeakHold?ip:r*inPeakHold+(1-r)*ip; outPeakHold=op>outPeakHold?op:r*outPeakHold+(1-r)*op;
 inRmsSmooth=ir>inRmsSmooth?a*inRmsSmooth+(1-a)*ir:r*inRmsSmooth+(1-r)*ir;
 outRmsSmooth=orr>outRmsSmooth?a*outRmsSmooth+(1-a)*orr:r*outRmsSmooth+(1-r)*orr;
 inPeakDb.store(juce::Decibels::gainToDecibels(inPeakHold+1e-9f)); outPeakDb.store(juce::Decibels::gainToDecibels(outPeakHold+1e-9f));
 inRmsDb.store(juce::Decibels::gainToDecibels(inRmsSmooth+1e-9f)); outRmsDb.store(juce::Decibels::gainToDecibels(outRmsSmooth+1e-9f)); grDb.store(-gr);
}
juce::AudioProcessorEditor* R2RAutoPunchCompressorAudioProcessor::createEditor(){return new R2RAutoPunchCompressorAudioProcessorEditor(*this);}
void R2RAutoPunchCompressorAudioProcessor::getStateInformation(juce::MemoryBlock& d){auto s=parameters.copyState();std::unique_ptr<juce::XmlElement>x(s.createXml());copyXmlToBinary(*x,d);}
void R2RAutoPunchCompressorAudioProcessor::setStateInformation(const void*d,int n){std::unique_ptr<juce::XmlElement>x(getXmlFromBinary(d,n));if(x&&x->hasTagName(parameters.state.getType()))parameters.replaceState(juce::ValueTree::fromXml(*x));}
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter(){return new R2RAutoPunchCompressorAudioProcessor();}