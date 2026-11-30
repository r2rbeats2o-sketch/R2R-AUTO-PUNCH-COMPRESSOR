#include "PluginEditor.h"
namespace { const juce::Colour bg(0xff070b12),panel(0xff101a26),cyan(0xff00d9ee),red(0xffff3158); float normDb(float d){return juce::jlimit(0.0f,1.0f,(d+60.0f)/60.0f);} }
R2RAutoPunchCompressorAudioProcessorEditor::R2RAutoPunchCompressorAudioProcessorEditor(R2RAutoPunchCompressorAudioProcessor& p)
 : AudioProcessorEditor(&p),processor(p)
{
 setSize(900,620); title.setText("R2R  /  AUTO PUNCH",juce::dontSendNotification);
 title.setFont(juce::Font(juce::FontOptions(30,juce::Font::bold)));title.setColour(juce::Label::textColourId,juce::Colour(0xffeafcff));addAndMakeVisible(title);
 subtitle.setText("INTELLIGENT DYNAMICS  •  TRANSIENT PRESERVE  •  REAL-TIME ANALYSIS",juce::dontSendNotification);
 subtitle.setFont(juce::Font(juce::FontOptions(11,juce::Font::bold)));subtitle.setColour(juce::Label::textColourId,cyan);addAndMakeVisible(subtitle);
 juce::Slider* s[]{&amount,&punch,&speed,&mix,&output,&ceiling}; const char* ids[]{"amount","punch","speed","mix","output","ceiling"};
 for(int i=0;i<6;++i){s[i]->setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);s[i]->setTextBoxStyle(juce::Slider::TextBoxBelow,false,78,20);
  s[i]->setColour(juce::Slider::rotarySliderFillColourId,cyan);s[i]->setColour(juce::Slider::rotarySliderOutlineColourId,juce::Colour(0xff263b49));
  s[i]->setColour(juce::Slider::thumbColourId,red);s[i]->setColour(juce::Slider::textBoxTextColourId,juce::Colour(0xffeafcff));
  s[i]->setColour(juce::Slider::textBoxBackgroundColourId,juce::Colour(0xff111c27));s[i]->setColour(juce::Slider::textBoxOutlineColourId,juce::Colours::transparentBlack);addAndMakeVisible(*s[i]);
  labels[i]=new juce::Label();labels[i]->setText(names[i],juce::dontSendNotification);labels[i]->setJustificationType(juce::Justification::centred);
  labels[i]->setFont(juce::Font(juce::FontOptions(10.5f,juce::Font::bold)));labels[i]->setColour(juce::Label::textColourId,juce::Colour(0xff9eb5c4));addAndMakeVisible(*labels[i]);
  attachments[i]=std::make_unique<Attachment>(processor.parameters,ids[i],*s[i]);}
 startTimerHz(30);
}
void R2RAutoPunchCompressorAudioProcessorEditor::paint(juce::Graphics& g)
{
 g.fillAll(bg);g.setColour(panel);g.fillRoundedRectangle(18,16,864,588,18);g.setColour(juce::Colour(0x5531dff2));g.drawRoundedRectangle(18,16,864,588,18,1);
 g.setColour(cyan);g.fillRoundedRectangle(18,16,4,588,2);g.setColour(juce::Colour(0xff203442));g.drawLine(40,94,858,94,1);
 const juce::Rectangle<float>w(42,112,816,174);g.setColour(juce::Colour(0xff09121c));g.fillRoundedRectangle(w,10);g.setColour(juce::Colour(0xff1c3543));
 for(int i=0;i<=8;++i)g.drawVerticalLine(juce::roundToInt(w.getX()+w.getWidth()*i/8.0f),w.getY()+8,w.getBottom()-8);
 for(int i=0;i<=4;++i)g.drawHorizontalLine(juce::roundToInt(w.getY()+w.getHeight()*i/4.0f),w.getX()+8,w.getRight()-8);
 g.setColour(juce::Colour(0xff45606d));g.drawHorizontalLine(juce::roundToInt(w.getCentreY()),w.getX()+8,w.getRight()-8);
 juce::Path trace;for(int i=0;i<512;++i){float x=w.getX()+8+(w.getWidth()-16)*i/511.0f;
  float lo=juce::jlimit(-1.0f,1.0f,processor.getWaveformMin(i)),hi=juce::jlimit(-1.0f,1.0f,processor.getWaveformMax(i));
  trace.startNewSubPath(x,w.getCentreY()-hi*w.getHeight()*0.43f);trace.lineTo(x,w.getCentreY()-lo*w.getHeight()*0.43f);}
 g.setColour(juce::Colour(0x4400d9ee));g.strokePath(trace,juce::PathStrokeType(4));g.setColour(cyan);g.strokePath(trace,juce::PathStrokeType(1.2f));
 g.setColour(juce::Colour(0xff9eb5c4));g.setFont(juce::Font(juce::FontOptions(9.5f,juce::Font::bold)));g.drawText("POST PROCESS WAVEFORM  /  LIVE",54,116,280,16,juce::Justification::left);
 auto meter=[&](int x,const juce::String& name,float peak,float truePeak,float rms,juce::Colour colour){int y=308,mw=340,mh=18;
  g.setColour(juce::Colour(0xff9eb5c4));g.setFont(juce::Font(juce::FontOptions(10,juce::Font::bold)));g.drawText(name,x,y-20,90,16,juce::Justification::left);
  g.setColour(juce::Colour(0xff09121c));g.fillRoundedRectangle(float(x),float(y),float(mw),float(mh),5);
  g.setColour(colour.withAlpha(0.32f));g.fillRoundedRectangle(float(x),float(y),mw*normDb(rms),float(mh),5);
  g.setColour(colour);g.fillRoundedRectangle(float(x),float(y+3),mw*normDb(peak),4,2);\n  const float tpX=float(x)+mw*normDb(truePeak);g.setColour(juce::Colour(0xffffe08a));g.drawLine(tpX,float(y-2),tpX,float(y+mh+2),2.0f);
  g.setColour(juce::Colour(0xff9eb5c4));g.setFont(juce::Font(juce::FontOptions(9)));g.drawText("-60",x,y+21,34,13,juce::Justification::left);
  g.drawText("-30",x+mw/2-15,y+21,34,13,juce::Justification::centred);g.drawText("0 dB",x+mw-40,y+21,40,13,juce::Justification::right);
  g.setColour(colour);g.setFont(juce::Font(juce::FontOptions(10,juce::Font::bold)));g.drawText("PK "+juce::String(peak,1)+"   TP "+juce::String(truePeak,1)+"   RMS "+juce::String(rms,1)+" dB",x,y+38,mw,16,juce::Justification::left);};
 meter(52,"INPUT",processor.getInputPeakDb(),processor.getInputTruePeakDb(),processor.getInputRmsDb(),cyan);meter(500,"OUTPUT",processor.getOutputPeakDb(),processor.getOutputTruePeakDb(),processor.getOutputRmsDb(),red);
 g.setColour(juce::Colour(0xff203442));g.drawLine(40,390,858,390,1);g.setColour(juce::Colour(0xff9eb5c4));g.setFont(juce::Font(juce::FontOptions(10,juce::Font::bold)));
 g.drawText("GAIN REDUCTION",52,400,130,18,juce::Justification::left);float gr=juce::jlimit(0.0f,18.0f,-processor.getGainReductionDb());
 g.setColour(juce::Colour(0xff09121c));g.fillRoundedRectangle(52,422,796,14,5);g.setColour(red);g.fillRoundedRectangle(52,422,796*gr/18.0f,14,5);
 g.setColour(juce::Colour(0xffff9aac));g.setFont(juce::Font(juce::FontOptions(11,juce::Font::bold)));g.drawText(juce::String(gr,1)+" dB",755,397,90,20,juce::Justification::right);
 g.setColour(cyan);g.setFont(juce::Font(juce::FontOptions(9.5f,juce::Font::bold)));g.drawText("R2R AUDIO  /  DYNAMICS SERIES",48,576,300,16,juce::Justification::left);g.setColour(red);g.fillEllipse(844,46,8,8);
}
void R2RAutoPunchCompressorAudioProcessorEditor::resized()
{
 title.setBounds(42,28,440,42);subtitle.setBounds(44,68,650,18);juce::Slider*s[]{&amount,&punch,&speed,&mix,&output,&ceiling};
 for(int i=0;i<6;++i){int x=54+i*132;labels[i]->setBounds(x,456,126,18);s[i]->setBounds(x+10,472,106,104);}
}
void R2RAutoPunchCompressorAudioProcessorEditor::timerCallback(){repaint();}