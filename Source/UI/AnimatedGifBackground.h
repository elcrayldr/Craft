#pragma once
#include <JuceHeader.h>
#include <vector>\n\nstruct GIF_WHDR;

class AnimatedGifBackground final {
public:
    AnimatedGifBackground();
    void advance(int elapsedMilliseconds);
    void draw(juce::Graphics& g, juce::Rectangle<float> area) const;

private:
    struct Frame {
        juce::Image image;
        int delayMs = 80;
    };
    static void frameWriter(void* context, struct GIF_WHDR* header);
    void appendFrame(const struct GIF_WHDR& header);
    void load();

    std::vector<Frame> frames;
    juce::Image canvas;
    juce::Image previousCanvas;
    juce::Rectangle<int> previousFrameArea;
    int previousDisposal = 0;
    int frameIndex = 0;
    int elapsedMs = 0;
    int pendingDelayMs = 0;
    int sampleStep = 1;
    int storedFrameCount = 0;
};