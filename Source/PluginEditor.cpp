#include "PluginEditor.h"

static const char* names[] = {"NOISE","TUNE","PITCH","EQ","CHANNEL EQ","COMP","SAT","DE-ESS","DOUBLER","DELAY","REVERB","STEREO","LIMITER","FLANGER","CHORUS","PHASER","FLANGUS"};
static const juce::Colour colours[] = {
    juce::Colour(0xff777b83), juce::Colour(0xffd9a65e), juce::Colour(0xffb98ad9),
    juce::Colour(0xffc7a77b), juce::Colour(0xff9d927f), juce::Colour(0xffb5b5bb),
    juce::Colour(0xffff572e), juce::Colour(0xffe78a9c), juce::Colour(0xffb58ad9),
    juce::Colour(0xffb9a16e), juce::Colour(0xffc39be8), juce::Colour(0xff6ec8c1),
    juce::Colour(0xffe0c65e), juce::Colour(0xffdb8a56), juce::Colour(0xff8fcf77),
    juce::Colour(0xff8e7bd4), juce::Colour(0xffd77bb7)
};
SpongePunchAudioProcessorEditor::SpongePunchAudioProcessorEditor(SpongePunchAudioProcessor& p) : AudioProcessorEditor(&p), processor(p)
{
    setSize(1120, 690); setResizable(true,true); setResizeLimits(850,560,1600,1000);
    title.setText("SPONGE PUNCH",juce::dontSendNotification); title.setColour(juce::Label::textColourId,juce::Colours::white); title.setFont(juce::Font(25.0f,juce::Font::bold)); addAndMakeVisible(title);
    presetLabel.setText("ARTIST STYLE",juce::dontSendNotification); presetLabel.setColour(juce::Label::textColourId,juce::Colour(0xffaaa6b5)); addAndMakeVisible(presetLabel);
    const char* artists[] = {"WHITENER","BENJAMINGOTBENZ","3GOTH2002","SCALLY MILANO","KAI ANGEL","9MICE"};
    for(int i=0;i<6;++i) artistBox.addItem(artists[i],i+1); artistBox.setSelectedId(1); artistBox.onChange=[this]{setArtist(artistBox.getSelectedId()-1);}; addAndMakeVisible(artistBox);
    auto setupButton=[this](juce::TextButton& b){ addAndMakeVisible(b); b.setColour(juce::TextButton::buttonColourId,juce::Colour(0xff28242e)); b.setColour(juce::TextButton::textColourOffId,juce::Colours::white); };
    setupButton(liveAuto); setupButton(recordButton); setupButton(addButton); setupButton(deleteButton); setupButton(bypassButton);
    liveAuto.onClick=[this]{bool v=!processor.isAdaptive();processor.setAdaptive(v);liveAuto.setButtonText(v?"LIVE AUTO: ON":"LIVE AUTO: OFF");};
    recordButton.onClick=[this]{processor.setAdaptive(true);liveAuto.setButtonText("LIVE AUTO: ON");status.setText("INPUT ANALYSIS RUNNING — sing into the FL Studio input",juce::dontSendNotification);};
    addButton.onClick=[this]{showModuleMenu();};
    deleteButton.onClick=[this]{auto o=processor.getModuleOrder();if(!o.isEmpty())processor.removeModule(o.getLast());rebuildPedals();};
    bypassButton.onClick=[this]{static bool bypass=false;bypass=!bypass;for(int i=0;i<SpongePunchAudioProcessor::ModuleCount;++i)processor.setModuleEnabled(i,!bypass);bypassButton.setButtonText(bypass?"ENABLE ALL":"BYPASS ALL");repaint();};
    auto setupSlider=[this](juce::Slider& s,const juce::String& name){s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);s.setTextBoxStyle(juce::Slider::TextBoxBelow,false,70,18);s.setColour(juce::Slider::rotarySliderFillColourId,juce::Colour(0xffd78bff));addAndMakeVisible(s);};
    setupSlider(input,"Input");setupSlider(output,"Output");setupSlider(mix,"Mix");setupSlider(tune,"Tune");setupSlider(drive,"Drive");setupSlider(reverb,"Reverb");setupSlider(delay,"Delay");
    input.setRange(-24,24,0.1);output.setRange(-24,24,0.1);mix.setRange(0,100,1);tune.setRange(0,100,1);drive.setRange(0,24,0.1);reverb.setRange(0,100,1);delay.setRange(0,100,1);
    input.setValue(0);output.setValue(0);mix.setValue(100);tune.setValue(55);drive.setValue(5);reverb.setValue(18);delay.setValue(0);
    status.setColour(juce::Label::textColourId,juce::Colour(0xffaaa6b5));addAndMakeVisible(status);
    hint.setText("DRAG PEDALS TO REORDER  •  CLICK TO BYPASS  •  REMOVE TO PULL OUT OF THE CHAIN",juce::dontSendNotification);hint.setColour(juce::Label::textColourId,juce::Colour(0xff77727d));addAndMakeVisible(hint);
    rebuildPedals(); startTimerHz(12);
}
SpongePunchAudioProcessorEditor::~SpongePunchAudioProcessorEditor(){stopTimer();}
void SpongePunchAudioProcessorEditor::setArtist(int i){processor.applyArtistPreset(i);status.setText("Artist profile loaded. Adjust to taste for your voice and song key.",juce::dontSendNotification);}
void SpongePunchAudioProcessorEditor::rebuildPedals(){pedals.clear();for(auto id:processor.getModuleOrder()){auto* p=pedals.add(new Pedal(*this,id));addAndMakeVisible(p);}resized();repaint();}
void SpongePunchAudioProcessorEditor::showModuleMenu(){juce::PopupMenu m;for(int i=0;i<SpongePunchAudioProcessor::ModuleCount;++i)m.addItem(i+1,names[i]);m.showMenuAsync(juce::PopupMenu::Options().withTargetComponent(&addButton),[this](int r){if(r>0){processor.addModule(r-1);rebuildPedals();}});}
void SpongePunchAudioProcessorEditor::timerCallback(){status.setText("IN " + juce::String(processor.getInputLevel(),3) + "   OUT " + juce::String(processor.getOutputLevel(),3) + (processor.isAdaptive()?"   LIVE AUTO • pitch estimate "+juce::String(processor.getDetectedPitch(),0)+" Hz":""),juce::dontSendNotification);repaint();}
void SpongePunchAudioProcessorEditor::paint(juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();
    g.fillAll(juce::Colour(0xff111014));
    juce::ColourGradient bg(juce::Colour(0xff29232b), 0, 0, juce::Colour(0xff111014), 0, (float)getHeight(), false);
    g.setGradientFill(bg); g.fillRoundedRectangle(bounds.reduced(7), 18.0f);
    // subtle studio texture and pink graffiti accents
    g.setColour(juce::Colour(0xffe58aaa).withAlpha(0.055f));
    for (int i=0;i<18;++i) g.drawLine((float)(i*83%getWidth()), 0.0f, (float)(i*83%getWidth()+110), (float)getHeight(), 1.0f);
    g.setColour(juce::Colour(0xffe58aaa).withAlpha(0.16f));
    g.setFont(juce::Font(12.0f,juce::Font::bold));
    g.drawText("★  SPONGE PUNCH  ★", 20, 7, 250, 22, juce::Justification::centredLeft);

    // Main pedalboard and voice panel
    g.setColour(juce::Colour(0xff09090c).withAlpha(0.94f)); g.fillRoundedRectangle(chainArea.toFloat(), 16.0f);
    g.setColour(juce::Colour(0xffb95f83).withAlpha(0.48f)); g.drawRoundedRectangle(chainArea.toFloat(), 16.0f, 1.2f);
    // soft pink patch cables behind the pedals
    for(int i=1;i<pedals.size();++i) {
        auto a=pedals[i-1]->getBounds().toFloat(); auto b=pedals[i]->getBounds().toFloat();
        float y=a.getCentreY(); juce::Path cable; cable.startNewSubPath(a.getRight()-5,y);
        cable.cubicTo(a.getRight()+18,y+20,b.getX()-18,b.getCentreY()+20,b.getX()+5,b.getCentreY());
        g.setColour(juce::Colour(0xffd77e9f).withAlpha(0.18f)); g.strokePath(cable,juce::PathStrokeType(9.0f));
        g.setColour(juce::Colour(0xffd77e9f)); g.strokePath(cable,juce::PathStrokeType(3.0f));
        g.setColour(juce::Colour(0xffffc0d5)); g.fillEllipse(a.getRight()-7,y-3,6,6); g.fillEllipse(b.getX()+1,b.getCentreY()-3,6,6);
    }
    // Right-hand calibration / live monitor card
    auto side = juce::Rectangle<float>((float)chainArea.getRight()+10.0f,(float)chainArea.getY(),(float)(getWidth()-chainArea.getRight()-28),(float)chainArea.getHeight());
    g.setColour(juce::Colour(0xff211923)); g.fillRoundedRectangle(side,14.0f);
    g.setColour(juce::Colour(0xffd77e9f)); g.drawRoundedRectangle(side,14.0f,1.3f);
    g.setColour(juce::Colour(0xffffc3d6)); g.setFont(juce::Font(15.0f,juce::Font::bold));
    g.drawFittedText("CALIBRATE\nMY VOICE",side.toNearestInt().reduced(10).withHeight(48),juce::Justification::centred,2);
    auto ring=side.withSizeKeepingCentre(82,82).withY(side.getY()+72);
    g.setColour(juce::Colour(0xff593346)); g.drawEllipse(ring,8.0f);
    g.setColour(juce::Colour(0xffd77e9f));

juce::Path arcPath;
arcPath.addArc(
    ring.getX(),
    ring.getY(),
    ring.getWidth(),
    ring.getHeight(),
    -juce::MathConstants<float>::halfPi,
    juce::MathConstants<float>::pi * 1.35f,
    true
);

g.strokePath(arcPath, juce::PathStrokeType(6.0f));
    g.setColour(juce::Colours::white); g.setFont(juce::Font(22.0f,juce::Font::bold)); g.drawText("20s",ring.toNearestInt(),juce::Justification::centred);
    g.setFont(juce::Font(11.0f)); g.setColour(juce::Colour(0xffd4bdc8));
    g.drawFittedText("ANALYZE TIMBRE\nDETECT PITCH RANGE\nMATCH PARAMETERS\n\nLIVE INPUT METER",side.toNearestInt().reduced(12).withTrimmedTop(164),juce::Justification::centredLeft,5);
    float level=juce::jlimit(0.0f,1.0f,processor.getInputLevel()*3.0f);
    auto meter=side.withTrimmedTop(side.getHeight()-24).reduced(12,0);
    g.setColour(juce::Colour(0xff49313d));g.fillRoundedRectangle(meter,4.0f);
    g.setColour(juce::Colour(0xffd77e9f));g.fillRoundedRectangle(meter.withWidth(meter.getWidth()*level),4.0f);

    // Full 17-effect library visual grid
    g.setColour(juce::Colour(0xff211d25)); g.fillRoundedRectangle(libraryArea.toFloat(),14.0f);
    g.setColour(juce::Colour(0xffb95f83).withAlpha(0.55f)); g.drawRoundedRectangle(libraryArea.toFloat(),14.0f,1.0f);
    g.setColour(juce::Colour(0xffffc3d6)); g.setFont(juce::Font(14.0f,juce::Font::bold));
    g.drawText("БИБЛИОТЕКА ПЕДАЛЕЙ  (17)",libraryArea.getX()+14,libraryArea.getY()+7,250,20,juce::Justification::centredLeft);
    auto grid=libraryArea.reduced(12); grid.removeFromTop(30);
    const int cols=9, rows=2; const float gap=7.0f; float cellW=(grid.getWidth()-gap*(cols-1))/(float)cols; float cellH=(grid.getHeight()-gap*(rows-1))/(float)rows;
    for(int i=0;i<SpongePunchAudioProcessor::ModuleCount;++i){
        int row=i/cols,col=i%cols; juce::Rectangle<float> cell(grid.getX()+col*(cellW+gap),grid.getY()+row*(cellH+gap),cellW,cellH);
        g.setColour(juce::Colour(0xff302832));g.fillRoundedRectangle(cell,7.0f);
        g.setColour(colours[i].withAlpha(0.85f));g.drawRoundedRectangle(cell,7.0f,1.0f);
        auto body=cell.reduced(8,7).withHeight(cell.getHeight()*0.53f);
        g.setColour(colours[i].darker(0.8f));g.fillRoundedRectangle(body.translated(0,3),5.0f);
        juce::ColourGradient pedalGrad(colours[i].brighter(0.32f),body.getX(),body.getY(),colours[i].darker(0.55f),body.getRight(),body.getBottom(),false);
        g.setGradientFill(pedalGrad);g.fillRoundedRectangle(body,5.0f);
        g.setColour(juce::Colours::white.withAlpha(0.8f));g.fillEllipse(body.getCentreX()-4,body.getCentreY()-4,8,8);
        g.setColour(juce::Colours::white);g.setFont(juce::Font(juce::jmin(10.0f,cellW*0.12f),juce::Font::bold));
        g.drawFittedText(names[i],cell.toNearestInt().withTrimmedTop((int)(cellH*0.61f)),juce::Justification::centred,1);
    }
}
void SpongePunchAudioProcessorEditor::resized()
{
    auto r=getLocalBounds().reduced(16);
    title.setBounds(r.removeFromTop(34).removeFromLeft(260));
    auto top=r.removeFromTop(40); presetLabel.setBounds(top.removeFromLeft(105)); artistBox.setBounds(top.removeFromLeft(225).reduced(2));
    liveAuto.setBounds(top.removeFromLeft(125).reduced(2)); recordButton.setBounds(top.removeFromLeft(140).reduced(2)); bypassButton.setBounds(top.removeFromLeft(105).reduced(2));
    r.removeFromTop(8);
    const int libH=juce::jmax(150,(int)(getHeight()*0.30f));
    libraryArea=r.removeFromBottom(libH);
    r.removeFromBottom(8);
    auto controls=r.removeFromBottom(86); auto cw=controls.getWidth()/7;
    juce::Slider* sliders[]={&input,&output,&mix,&tune,&drive,&reverb,&delay};
    for(int i=0;i<7;++i)sliders[i]->setBounds(controls.removeFromLeft(cw).reduced(5,0));
    chainArea=r;
    const int sidebarW=juce::jlimit(175,235,chainArea.getWidth()/4);
    auto pedalBounds=chainArea.withWidth(chainArea.getWidth()-sidebarW-12).reduced(10,18);
    int count=juce::jmax(1,pedals.size()); int w=juce::jlimit(70,112,(pedalBounds.getWidth()-7*(count-1))/count);
    int total=count*w+(count-1)*7; int x=pedalBounds.getX()+juce::jmax(0,(pedalBounds.getWidth()-total)/2);
    for(auto* p:pedals){p->setBounds(x,pedalBounds.getY(),w,pedalBounds.getHeight());x+=w+7;}
    addButton.setBounds(libraryArea.getRight()-108,libraryArea.getY()+5,96,24);
    deleteButton.setBounds(libraryArea.getRight()-212,libraryArea.getY()+5,96,24);
    hint.setBounds(libraryArea.getX()+14,libraryArea.getBottom()-22,libraryArea.getWidth()-230,18);
    status.setBounds(r.removeFromBottom(0));
}
void SpongePunchAudioProcessorEditor::Pedal::paint(juce::Graphics& g){auto r=getLocalBounds().toFloat().reduced(2);auto c=colours[module].withSaturation(0.55f);g.setColour(juce::Colour(0xff050507).withAlpha(0.9f));g.fillRoundedRectangle(r.translated(0,5),12);g.setGradientFill(juce::ColourGradient(c.brighter(0.30f),r.getX(),r.getY(),c.darker(0.78f),r.getRight(),r.getBottom(),false));g.fillRoundedRectangle(r.reduced(2),11);g.setColour(juce::Colours::white.withAlpha(0.16f));g.drawLine(r.getX()+8,r.getY()+5,r.getRight()-8,r.getY()+5,1.4f);g.setColour(juce::Colours::black.withAlpha(0.55f));g.drawRoundedRectangle(r.reduced(4),9,2);g.setColour(juce::Colours::white);g.setFont(juce::Font(juce::jmin(16.0f,r.getWidth()*0.17f),juce::Font::bold));g.drawFittedText(names[module],getLocalBounds().reduced(4).withY(12).withHeight(28),juce::Justification::centred,1);g.setColour(owner.processor.isModuleEnabled(module)?juce::Colour(0xffe9b65b):juce::Colour(0xff55515a));g.fillEllipse(r.getCentreX()-9,r.getY()+48,18,18);g.setColour(juce::Colour(0xff171717));g.fillEllipse(r.getCentreX()-6,r.getY()+51,12,12);g.setColour(juce::Colour(0xff242020));g.fillRoundedRectangle(r.withTrimmedTop(88).withTrimmedBottom(r.getHeight()*0.26f),6);g.setColour(c.brighter());g.drawRoundedRectangle(r.withTrimmedTop(88).withTrimmedBottom(r.getHeight()*0.26f),6,1.2f);g.setColour(juce::Colours::white.withAlpha(0.8f));g.setFont(11);g.drawFittedText("FX PEDAL",getLocalBounds().withTrimmedTop(getHeight()-28),juce::Justification::centred,1);}
void SpongePunchAudioProcessorEditor::Pedal::mouseDown(const juce::MouseEvent&){owner.dragged=module;}
void SpongePunchAudioProcessorEditor::Pedal::mouseDrag(const juce::MouseEvent& e){if(owner.dragged>=0){auto pt=e.getEventRelativeTo(&owner).getPosition();for(int i=0;i<owner.pedals.size();++i)if(owner.pedals[i]->getBounds().contains(pt)){auto o=owner.processor.getModuleOrder();int from=o.indexOf(owner.dragged);if(from>=0&&from!=i){o.remove(from);o.insert(i,owner.dragged);owner.processor.setModuleOrder(o);owner.rebuildPedals();owner.dragged=-1;}break;}}}
void SpongePunchAudioProcessorEditor::Pedal::mouseUp(const juce::MouseEvent& e){if(e.getDistanceFromDragStart()<5){owner.processor.setModuleEnabled(module,!owner.processor.isModuleEnabled(module));repaint();}owner.dragged=-1;}
