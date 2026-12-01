#include "AnimatedGifBackground.h"
#include "../ThirdParty/gif_load.h"
#include <BinaryData.h>
#include <cmath>
#include <utility>

namespace {
juce::Image soften(const juce::Image& source) {
    if (!source.isValid()) return source;
    const int width = source.getWidth();
    const int height = source.getHeight();
    auto reduced = source.rescaled(juce::jmax(1, width / 3), juce::jmax(1, height / 3),
                                   juce::Graphics::lowResamplingQuality);
    return reduced.rescaled(width, height, juce::Graphics::mediumResamplingQuality);
}

int decodedInterlaceRow(int actualRow, int height) {
    const int starts[4] = { 0, 4, 2, 1 };
    const int steps[4] = { 8, 8, 4, 2 };
    int decoded = 0;
    for (int pass = 0; pass < 4; ++pass) {
        const int count = height > starts[pass]
            ? (height - starts[pass] + steps[pass] - 1) / steps[pass] : 0;
        if (actualRow >= starts[pass] && (actualRow - starts[pass]) % steps[pass] == 0) {
            const int rowInPass = (actualRow - starts[pass]) / steps[pass];
            return decoded + rowInPass;
        }
        decoded += count;
    }
    return actualRow;
}
}

AnimatedGifBackground::AnimatedGifBackground() { load(); }

void AnimatedGifBackground::load() {
    frames.clear();
    juce::MemoryBlock bytes(BinaryData::CraftBackground_gif,
                            (size_t) BinaryData::CraftBackground_gifSize);
    const auto loaded = GIF_Load(bytes.getData(), (long) bytes.getSize(),
                                 &AnimatedGifBackground::frameWriter,
                                 nullptr, this, 0);
    if (loaded <= 0 || frames.empty()) {
        auto firstFrame = juce::GIFImageFormat::loadFrom(bytes.getData(), bytes.getSize());
        if (firstFrame.isValid()) {
            firstFrame = firstFrame.rescaled(480, 270, juce::Graphics::highResamplingQuality);
            firstFrame = soften(firstFrame);
            frames.push_back({ firstFrame, 100 });
        }
    }
    frameIndex = 0;
    elapsedMs = 0;
}

void AnimatedGifBackground::frameWriter(void* context, GIF_WHDR* header) {
    if (context != nullptr && header != nullptr)
        static_cast<AnimatedGifBackground*>(context)->appendFrame(*header);
}

void AnimatedGifBackground::appendFrame(const GIF_WHDR& h) {
    if (h.xdim <= 0 || h.ydim <= 0 || h.frxd <= 0 || h.fryd <= 0 || h.bptr == nullptr || h.cpal == nullptr)
        return;

    const int sourceWidth = (int) h.xdim;
    const int sourceHeight = (int) h.ydim;
    // Keep the GIF's native pixel dimensions. Scaling is handled only at draw time,
    // and only when the editor is smaller than the source image.
    const int targetWidth = sourceWidth;
    const int targetHeight = sourceHeight;

    if (!canvas.isValid())
        canvas = juce::Image(juce::Image::ARGB, targetWidth, targetHeight, true);

    if (previousDisposal == GIF_BKGD && previousFrameArea.getWidth() > 0) {
        juce::Graphics cg(canvas);
        cg.setColour(juce::Colours::transparentBlack);
        cg.setOpacity(1.0f);
        cg.fillRect(previousFrameArea);
    } else if (previousDisposal == GIF_PREV && previousCanvas.isValid()) {
        canvas = previousCanvas.createCopy();
    }

    const int frameX = (int) std::lround((double) h.frxo * targetWidth / sourceWidth);
    const int frameY = (int) std::lround((double) h.fryo * targetHeight / sourceHeight);
    const int frameW = juce::jmax(1, (int) std::lround((double) h.frxd * targetWidth / sourceWidth));
    const int frameH = juce::jmax(1, (int) std::lround((double) h.fryd * targetHeight / sourceHeight));
    const juce::Rectangle<int> frameArea(frameX, frameY, frameW, frameH);

    if (h.mode == GIF_PREV)
        previousCanvas = canvas.createCopy();

    for (int dy = 0; dy < frameH; ++dy) {
        const int sourceY = juce::jlimit(0, (int) h.fryd - 1,
            (int) ((int64_t) dy * h.fryd / frameH));
        const int decodedY = h.intr ? decodedInterlaceRow(sourceY, (int) h.fryd) : sourceY;
        for (int dx = 0; dx < frameW; ++dx) {
            const int sourceX = juce::jlimit(0, (int) h.frxd - 1,
                (int) ((int64_t) dx * h.frxd / frameW));
            const auto paletteIndex = h.bptr[(size_t) decodedY * (size_t) h.frxd + (size_t) sourceX];
            if ((long) paletteIndex == h.tran)
                continue;
            const auto& colour = h.cpal[paletteIndex];
            const int px = frameX + dx, py = frameY + dy;
            if (px >= 0 && py >= 0 && px < canvas.getWidth() && py < canvas.getHeight())
                canvas.setPixelAt(px, py, juce::Colour(colour.R, colour.G, colour.B));
        }
    }

    previousFrameArea = frameArea;
    previousDisposal = (int) h.mode;
    const int delay = h.time > 0 ? (int) h.time * 10 : 80;
    pendingDelayMs += juce::jlimit(40, 1000, delay);

    const int totalFrames = juce::jmax(1, (int) h.nfrm);
    sampleStep = juce::jmax(1, (totalFrames + 99) / 100);
    const bool keepFrame = ((int) h.ifrm % sampleStep == 0) || ((int) h.ifrm >= totalFrames);
    if (keepFrame && frames.size() < 100) {
        auto frame = canvas.createCopy();
        frame = soften(frame);
        frames.push_back({ std::move(frame), juce::jmax(40, pendingDelayMs) });
        pendingDelayMs = 0;
        ++storedFrameCount;
    }
}

void AnimatedGifBackground::advance(int elapsedMilliseconds) {
    if (frames.size() < 2)
        return;
    elapsedMs += juce::jmax(0, elapsedMilliseconds);
    int safety = 0;
    while (elapsedMs >= frames[(size_t) frameIndex].delayMs && safety++ < 8) {
        elapsedMs -= frames[(size_t) frameIndex].delayMs;
        frameIndex = (frameIndex + 1) % (int) frames.size();
    }
}

void AnimatedGifBackground::draw(juce::Graphics& g, juce::Rectangle<float> area) const {
    if (frames.empty()) {
        g.fillAll(juce::Colour(0xff26394b));
        return;
    }
    g.setImageResamplingQuality(juce::Graphics::mediumResamplingQuality);
    g.drawImageWithin(frames[(size_t) frameIndex].image, area.getX(), area.getY(),
                      (int) area.getWidth(), (int) area.getHeight(),
                      juce::RectanglePlacement(juce::RectanglePlacement::centred
                          | juce::RectanglePlacement::onlyReduceInSize));
    // Slight dark veil increases contrast without obscuring the animated scene.
    g.setColour(juce::Colour(0xff08111c).withAlpha(0.17f));
    g.fillRect(area);
}