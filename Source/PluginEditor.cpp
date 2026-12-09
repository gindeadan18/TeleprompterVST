#include "PluginEditor.h"

TeleprompterEditor::TeleprompterEditor (TeleprompterProcessor& p)
    : AudioProcessorEditor (&p), proc (p)
{
    addAndMakeVisible (reader);
    addChildComponent (scriptEditor);
    addAndMakeVisible (editButton);
    addAndMakeVisible (playButton);
    addAndMakeVisible (resetButton);
    addAndMakeVisible (highlightToggle);
    addAndMakeVisible (speedSlider);
    addAndMakeVisible (sizeSlider);
    addAndMakeVisible (speedLabel);
    addAndMakeVisible (sizeLabel);

    scriptEditor.setMultiLine (true, true);
    scriptEditor.setReturnKeyStartsNewLine (true);
    scriptEditor.setFont (juce::FontOptions (20.0f));
    scriptEditor.setText (proc.getScript(), false);
    scriptEditor.onTextChange = [this] { proc.setScript (scriptEditor.getText()); };

    editButton.onClick  = [this] { setEditing (! editing); };
    playButton.onClick  = [this] { togglePlay(); };
    reader.onClick      = [this] { togglePlay(); };
    reader.onFinished   = [this] { updatePlayButton(); };
    resetButton.setButtonText (T ("Inicio"));
    resetButton.onClick = [this] { reader.restart(); updatePlayButton(); };

    highlightToggle.setButtonText (T ("Resaltar línea actual"));
    highlightToggle.onClick = [this] { syncReader(); };

    speedLabel.setText (T ("Velocidad"), juce::dontSendNotification);
    sizeLabel.setText (T ("Tamaño"), juce::dontSendNotification);

    for (auto* s : { &speedSlider, &sizeSlider })
    {
        s->setSliderStyle (juce::Slider::LinearHorizontal);
        s->setTextBoxStyle (juce::Slider::TextBoxRight, false, 80, 24);
        s->onValueChange = [this] { syncReader(); };
    }
    speedSlider.setTextValueSuffix (" l/min");
    sizeSlider.setTextValueSuffix (" px");

    speedAttach     = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (proc.apvts, "speed", speedSlider);
    sizeAttach      = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (proc.apvts, "fontSize", sizeSlider);
    highlightAttach = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (proc.apvts, "highlight", highlightToggle);

    reader.setText (proc.getScript());
    syncReader();
    updatePlayButton();
    setEditing (proc.getScript().isEmpty());

    setResizable (true, true);
    setResizeLimits (520, 400, 2400, 1600);
    setSize (900, 700);
}

void TeleprompterEditor::syncReader()
{
    reader.setSpeed ((float) speedSlider.getValue());
    reader.setFontSize ((float) sizeSlider.getValue());
    reader.setHighlight (highlightToggle.getToggleState());
}

void TeleprompterEditor::updatePlayButton()
{
    playButton.setButtonText (reader.isPlaying() ? T ("Pausa") : T ("Reproducir"));
}

void TeleprompterEditor::togglePlay()
{
    if (editing) setEditing (false);
    reader.setPlaying (! reader.isPlaying());
    updatePlayButton();
}

void TeleprompterEditor::setEditing (bool shouldEdit)
{
    editing = shouldEdit;

    if (editing)
    {
        reader.setPlaying (false);
        updatePlayButton();
    }
    else
    {
        proc.setScript (scriptEditor.getText());
        reader.setText (proc.getScript());
    }

    scriptEditor.setVisible (editing);
    reader.setVisible (! editing);
    editButton.setButtonText (editing ? T ("Listo") : T ("Editar guion"));
}

void TeleprompterEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xff111111));
}

void TeleprompterEditor::resized()
{
    auto r = getLocalBounds().reduced (8);

    auto row1 = r.removeFromTop (34);
    editButton.setBounds (row1.removeFromLeft (130));  row1.removeFromLeft (6);
    playButton.setBounds (row1.removeFromLeft (120));  row1.removeFromLeft (6);
    resetButton.setBounds (row1.removeFromLeft (80));  row1.removeFromLeft (12);
    highlightToggle.setBounds (row1.removeFromLeft (220));

    r.removeFromTop (6);
    auto row2 = r.removeFromTop (30);
    auto half = row2.removeFromLeft (row2.getWidth() / 2);
    speedLabel.setBounds (half.removeFromLeft (80));
    speedSlider.setBounds (half);
    sizeLabel.setBounds (row2.removeFromLeft (80));
    sizeSlider.setBounds (row2);

    r.removeFromTop (6);
    reader.setBounds (r);
    scriptEditor.setBounds (r);
}
