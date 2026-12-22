#pragma once
#include "Widgets.h"

// Todo se dibuja a 1120 x 764 y se escala con la ventana
class ShopView : public juce::Component, public juce::FileDragAndDropTarget, private juce::Timer
{
public:
    static constexpr int W = 1120, H = 764;
    explicit ShopView (ShopProcessor&);
    ~ShopView() override;
    void paint (juce::Graphics&) override;
    void paintOverChildren (juce::Graphics&) override;
    void resized() override;
    void mouseDown (const juce::MouseEvent&) override;
    void mouseDrag (const juce::MouseEvent&) override;
    void mouseUp (const juce::MouseEvent&) override;
    bool isInterestedInFileDrag (const juce::StringArray&) override { return true; }
    void filesDropped (const juce::StringArray& f, int, int) override { proc.load (juce::File (f[0])); }

private:
    void timerCallback() override;
    void fillPresets();
    void stepMenu (int);
    float xFor (int sample, int total) const { return wave.getX() + 12 + (wave.getWidth() - 24) * (sample / (float) total); }
    static juce::Rectangle<float> pad (int i)
    {
        const int col = i % 4, row = i / 4;
        return { 16.0f + col * 66.0f + (row % 2) * 33.0f, 408.0f + row * 62.0f, 68, 68 };
    }
    static juce::Rectangle<float> stepBox (int i) { return { 18.0f + i * 33.6f + (i / 4) * 2.6f, 310.0f, 30.0f, 72.0f }; }
    static juce::Rectangle<int> knobArea (int i) { return { 322 + (i % 8) * 98, 394 + (i / 8) * 102, 96, 100 }; }
    static juce::Rectangle<float> lockArea (int i) { auto a = knobArea (i).toFloat(); return { a.getRight() - 16, a.getY() + 16, 11, 13 }; }

    ShopProcessor& proc;
    ShopLook look;
    Knob knobs[numKnobs];
    juce::Slider bpm;
    juce::ComboBox preset, style, key, scale, dlyTime, slicing, midiMode;
    juce::TextButton save { "Guardar" }, remove { "Borrar" }, transfer { "Transferir" }, open { "Abrir audio" },
                     play { "Tocar" }, generate { "Generar" }, back { U ("Atrás") }, fxRandom { "FX al azar" },
                     tape { "Cinta" }, unlock { "Soltar candados" }, sync { "Tempo FL" };
    EqView eqView;
    DragBox wavBox, midiBox;
    SaveBox saveBox;
    using SliderLink = juce::AudioProcessorValueTreeState::SliderAttachment;
    using BoxLink = juce::AudioProcessorValueTreeState::ComboBoxAttachment;
    using ButtonLink = juce::AudioProcessorValueTreeState::ButtonAttachment;
    std::unique_ptr<SliderLink> knobLinks[numKnobs], bpmLink;
    std::unique_ptr<BoxLink> boxLinks[5];
    std::unique_ptr<ButtonLink> syncLink, tapeLink, fxLink;
    std::unique_ptr<juce::FileChooser> chooser;
    juce::Array<juce::File> userFiles;
    juce::Rectangle<int> wave { 16, 76, 1088, 158 };
    std::shared_ptr<Sample> shownSample;
    float padFlash[16] {}, spin = 0, meter = 0;
    int pressedPad = -1, dragging = -1, dragPosition = 0, lastStep = -1, seenVersion = -1;
};

class ShopEditor : public juce::AudioProcessorEditor, public juce::DragAndDropContainer
{
public:
    explicit ShopEditor (ShopProcessor& p) : AudioProcessorEditor (p), view (p)
    {
        addAndMakeVisible (view);
        setResizable (true, true);
        setResizeLimits (ShopView::W * 7 / 10, ShopView::H * 7 / 10, ShopView::W * 16 / 10, ShopView::H * 16 / 10);
        getConstrainer()->setFixedAspectRatio (ShopView::W / (double) ShopView::H);
        float scale = 1.0f;
        if (auto* d = juce::Desktop::getInstance().getDisplays().getPrimaryDisplay())
            scale = juce::jlimit (0.7f, 1.0f, d->userArea.getHeight() * 0.86f / ShopView::H);
        setSize (juce::roundToInt (ShopView::W * scale), juce::roundToInt (ShopView::H * scale));
    }
    void resized() override
    {
        view.setBounds (0, 0, ShopView::W, ShopView::H);
        view.setTransform (juce::AffineTransform::scale (getWidth() / (float) ShopView::W));
    }
private:
    ShopView view;
};
