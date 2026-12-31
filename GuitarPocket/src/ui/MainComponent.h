#pragma once
#include <juce_audio_utils/juce_audio_utils.h>
#include "../devices/Advisor.h"

inline juce::String u(const std::string& s) { return juce::String::fromUTF8(s.c_str()); }
namespace col {
const juce::Colour bg(0xff121314), panel(0xff1e2023), line(0xff34373c), orange(0xffff7a1a), text(0xffeceae6), dim(0xff9a9da3);
}

class MainComponent : public juce::Component, private juce::ChangeListener {
public:
    MainComponent() {
        auto& lf = getLookAndFeel();
        lf.setColour(juce::TextButton::buttonColourId, col::panel);
        lf.setColour(juce::TextButton::buttonOnColourId, col::orange);
        lf.setColour(juce::TextButton::textColourOnId, col::bg);
        lf.setColour(juce::ComboBox::backgroundColourId, col::panel);
        lf.setColour(juce::PopupMenu::backgroundColourId, col::panel);
        lf.setColour(juce::ListBox::backgroundColourId, col::panel);
        const char* names[] = { "Inicio", "Amplificadores", "Efectos", "Pedalera", "Presets", "Configuración" };
        for (int i = 0; i < 6; ++i) {
            auto* b = nav.add(new juce::TextButton(u(names[i])));
            b->setClickingTogglesState(true);
            b->setRadioGroupId(1);
            b->onClick = [this, i] { show(i); };
            addAndMakeVisible(b);
        }
        // Sin callback de audio: en la Etapa 1 no suena nada, así que no hay riesgo de acople.
        error = devices.initialise(2, 2, nullptr, true);
        selector = std::make_unique<juce::AudioDeviceSelectorComponent>(devices, 0, 2, 0, 2, false, false, true, false);
        addChildComponent(*selector);
        report.setMultiLine(true);
        report.setReadOnly(true);
        report.setColour(juce::TextEditor::backgroundColourId, col::panel);
        addChildComponent(report);
        rescan.setButtonText("Volver a detectar");
        rescan.onClick = [this] {
            for (auto* t : devices.getAvailableDeviceTypes()) t->scanForDevices();
            refresh();
        };
        addChildComponent(rescan);
        devices.addChangeListener(this);
        setSize(1100, 700);
        nav[0]->setToggleState(true, juce::dontSendNotification);
        refresh();
        show(0);
    }
    ~MainComponent() override { devices.removeChangeListener(this); }

    void paint(juce::Graphics& g) override {
        g.fillAll(col::bg);
        g.setColour(col::panel);
        g.fillRect(0, 0, side, getHeight());
        g.setColour(col::orange);
        g.setFont(juce::FontOptions(22.0f, juce::Font::bold));
        g.drawText("GUITAR POCKET", 16, 18, side - 20, 30, juce::Justification::left);
        auto area = getLocalBounds().withTrimmedLeft(side).reduced(28);
        g.setColour(col::text);
        g.setFont(juce::FontOptions(28.0f, juce::Font::bold));
        g.drawText(nav[page]->getButtonText(), area.removeFromTop(44), juce::Justification::left);
        if (page == 0) paintHome(g, area);
        else if (page < 5) {
            const int stage[] = { 0, 5, 4, 6, 7 };
            g.setColour(col::dim);
            g.setFont(juce::FontOptions(17.0f));
            g.drawText(u("Todavía no implementado. Llega en la Etapa ") + juce::String(stage[page]) + ".",
                       area, juce::Justification::topLeft);
        }
    }
    void resized() override {
        int y = 70;
        for (auto* b : nav) { b->setBounds(12, y, side - 24, 40); y += 48; }
        auto area = getLocalBounds().withTrimmedLeft(side).reduced(28).withTrimmedTop(56);
        rescan.setBounds(area.removeFromBottom(36).removeFromLeft(180));
        area.removeFromBottom(12);
        selector->setBounds(area.removeFromLeft(area.getWidth() * 55 / 100));
        report.setBounds(area.withTrimmedLeft(16));
    }
private:
    void show(int p) {
        page = p;
        selector->setVisible(p == 5);
        report.setVisible(p == 5);
        rescan.setVisible(p == 5);
        repaint();
    }
    void changeListenerCallback(juce::ChangeBroadcaster*) override { refresh(); }
    void refresh() {
        std::vector<std::string> types;
        juce::String s;
        for (auto* t : devices.getAvailableDeviceTypes()) {
            auto ins = t->getDeviceNames(true), outs = t->getDeviceNames(false);
            if (ins.size() + outs.size() > 0) types.push_back(t->getTypeName().toStdString());
            s << t->getTypeName() << "\n  Entradas: " << (ins.isEmpty() ? "ninguna" : ins.joinIntoString("; "))
              << "\n  Salidas: " << (outs.isEmpty() ? "ninguna" : outs.joinIntoString("; ")) << "\n\n";
        }
        report.setText(u("Controlador recomendado: ") + u(gp::recommendType(types)) + "\n\n" + s
                       + (error.isEmpty() ? juce::String() : "Error: " + error));
        repaint();
    }
    void paintHome(juce::Graphics& g, juce::Rectangle<int> area) {
        auto* d = devices.getCurrentAudioDevice();
        auto setup = devices.getAudioDeviceSetup();
        const bool hasIn = d != nullptr && ! d->getActiveInputChannels().isZero();
        const bool hasOut = d != nullptr && ! d->getActiveOutputChannels().isZero();
        const juce::String in = hasIn ? setup.inputDeviceName : juce::String();
        // Banda de "jack": el estado de la cadena, de la guitarra a los audífonos.
        auto chain = area.removeFromTop(150);
        const juce::String title[] = { "Entrada", "Motor", "Salida" };
        const juce::String value[] = { hasIn ? in : "Sin entrada",
            d ? d->getTypeName() : "Sin dispositivo", hasOut ? setup.outputDeviceName : "Sin salida" };
        const bool ok[] = { hasIn, d != nullptr, hasOut };
        const int w = chain.getWidth() / 3;
        g.setColour(col::orange.withAlpha(0.6f));
        g.fillRect(chain.getX() + 20, chain.getCentreY() - 2, chain.getWidth() - 40, 4);
        for (int i = 0; i < 3; ++i) {
            auto box = chain.removeFromLeft(w).reduced(10, 16);
            g.setColour(col::panel);
            g.fillRoundedRectangle(box.toFloat(), 10.0f);
            g.setColour(ok[i] ? col::orange : col::line);
            g.fillEllipse((float) box.getRight() - 22, (float) box.getY() + 12, 10, 10);
            box.reduce(14, 10);
            g.setColour(col::dim);
            g.setFont(juce::FontOptions(14.0f));
            g.drawText(title[i], box.removeFromTop(22), juce::Justification::left);
            g.setColour(col::text);
            g.setFont(juce::FontOptions(16.0f));
            g.drawFittedText(value[i], box, juce::Justification::centredLeft, 3);
        }
        juce::String info = "Sin datos de audio.";
        if (d != nullptr)
            info = juce::String(d->getCurrentSampleRate(), 0) + " Hz\nBuffer: " + juce::String(d->getCurrentBufferSizeSamples())
                 + " muestras\nLatencia informada por el controlador: "
                 + juce::String(gp::latencyMs(d->getInputLatencyInSamples(), d->getOutputLatencyInSamples(),
                                              d->getCurrentSampleRate()), 1) + " ms";
        g.setColour(col::text);
        g.drawFittedText(info + "\n\n" + u(gp::inputWarning(in.toStdString())),
                         area.reduced(10), juce::Justification::topLeft, 10);
    }
    static constexpr int side = 200;
    int page = 0;
    juce::String error;
    juce::AudioDeviceManager devices;
    std::unique_ptr<juce::AudioDeviceSelectorComponent> selector;
    juce::OwnedArray<juce::TextButton> nav;
    juce::TextEditor report;
    juce::TextButton rescan;
};
