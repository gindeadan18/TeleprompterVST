#pragma once
#include "PluginProcessor.h"
#include <functional>

static inline juce::String T (const char* utf8) { return juce::String::fromUTF8 (utf8); }

//==============================================================================
// Zona de lectura: texto grande que se desplaza solo a velocidad fija.
class ReaderComponent : public juce::Component, private juce::Timer
{
public:
    std::function<void()> onFinished, onClick;

    ReaderComponent() { startTimerHz (60); }

    void setText (const juce::String& t)       { text = t; rebuild(); }
    void setSpeed (float linesPerMinute)       { speed = linesPerMinute; }
    void setHighlight (bool b)                 { highlight = b; repaint(); }
    bool isPlaying() const                     { return playing; }

    void setFontSize (float s)
    {
        if (juce::approximatelyEqual (s, fontSize)) return;
        const float ratio = s / fontSize;
        fontSize = s;
        scroll *= ratio;
        rebuild();
    }

    void setPlaying (bool p)
    {
        playing = p;
        lastTime = juce::Time::getMillisecondCounterHiRes();
    }

    void restart()
    {
        playing = false;
        scroll = 0.0f;
        repaint();
    }

    void resized() override { rebuild(); }

    void paint (juce::Graphics& g) override
    {
        g.fillAll (juce::Colours::black);

        if (lines.isEmpty())
        {
            g.setColour (juce::Colours::grey);
            g.setFont (juce::FontOptions (20.0f));
            g.drawFittedText (T ("Pulsa \"Editar guion\" y pega tu texto."), getLocalBounds(),
                              juce::Justification::centred, 2);
            return;
        }

        g.setFont (juce::Font (juce::FontOptions (fontSize)));

        const float lineH = fontSize * 1.5f;
        const float readY = (float) getHeight() * 0.35f;
        const int   cur   = juce::jlimit (0, lines.size() - 1, (int) std::floor (scroll / lineH));
        const float left  = (float) getWidth() * 0.11f;
        const float w     = (float) getWidth() * 0.78f;

        for (int i = 0; i < lines.size(); ++i)
        {
            const float y = readY + (float) i * lineH - scroll;
            if (y > (float) getHeight() || y + lineH < 0.0f) continue;

            const float alpha = highlight ? (i == cur ? 1.0f : 0.3f) : 1.0f;
            g.setColour (juce::Colours::white.withAlpha (alpha));
            g.drawText (lines[i], juce::Rectangle<float> (left, y, w, lineH),
                        juce::Justification::centred, false);
        }

        if (highlight)
        {
            g.setColour (juce::Colours::orange.withAlpha (0.8f));
            g.fillRect (6.0f, readY + lineH * 0.5f - 1.0f, 18.0f, 2.0f);
        }
    }

    void mouseDown (const juce::MouseEvent&) override { if (onClick) onClick(); }

    void mouseWheelMove (const juce::MouseEvent&, const juce::MouseWheelDetails& wheel) override
    {
        scroll -= wheel.deltaY * fontSize * 1.5f * 3.0f;
        clampScroll();
        repaint();
    }

private:
    juce::String text;
    juce::StringArray lines;
    float scroll = 0.0f, fontSize = 56.0f, speed = 45.0f;
    bool playing = false, highlight = true;
    double lastTime = 0.0;

    static float textWidth (const juce::Font& f, const juce::String& s)
    {
        juce::GlyphArrangement ga;
        ga.addLineOfText (f, s, 0.0f, 0.0f);
        return ga.getBoundingBox (0, -1, true).getWidth();
    }

    float maxScroll() const
    {
        return juce::jmax (0.0f, (float) (lines.size() - 1) * fontSize * 1.5f);
    }

    void clampScroll() { scroll = juce::jlimit (0.0f, maxScroll(), scroll); }

    void rebuild()
    {
        lines.clear();
        const float maxW = (float) getWidth() * 0.78f;
        if (maxW < 50.0f) return;

        juce::Font font { juce::FontOptions (fontSize) };
        juce::StringArray paragraphs;
        paragraphs.addLines (text);

        for (auto& p : paragraphs)
        {
            if (p.trim().isEmpty()) { lines.add (""); continue; }

            juce::StringArray words;
            words.addTokens (p, " \t", "");
            juce::String cur;

            for (auto& word : words)
            {
                if (word.isEmpty()) continue;
                auto test = cur.isEmpty() ? word : cur + " " + word;
                if (cur.isNotEmpty() && textWidth (font, test) > maxW) { lines.add (cur); cur = word; }
                else cur = test;
            }
            if (cur.isNotEmpty()) lines.add (cur);
        }

        clampScroll();
        repaint();
    }

    void timerCallback() override
    {
        const double now = juce::Time::getMillisecondCounterHiRes();
        const float dt = (float) ((now - lastTime) * 0.001);
        lastTime = now;
        if (! playing) return;

        scroll += (speed / 60.0f) * fontSize * 1.5f * dt;
        if (scroll >= maxScroll())
        {
            scroll = maxScroll();
            playing = false;
            if (onFinished) onFinished();
        }
        repaint();
    }
};

//==============================================================================
class TeleprompterEditor : public juce::AudioProcessorEditor
{
public:
    explicit TeleprompterEditor (TeleprompterProcessor&);
    ~TeleprompterEditor() override = default;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void setEditing (bool shouldEdit);
    void togglePlay();
    void updatePlayButton();
    void syncReader();

    TeleprompterProcessor& proc;
    bool editing = false;

    ReaderComponent reader;
    juce::TextEditor scriptEditor;
    juce::TextButton editButton, playButton, resetButton;
    juce::ToggleButton highlightToggle;
    juce::Slider speedSlider, sizeSlider;
    juce::Label speedLabel, sizeLabel;

    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> speedAttach, sizeAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> highlightAttach;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TeleprompterEditor)
};
