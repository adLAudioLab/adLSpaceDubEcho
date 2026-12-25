#include "PluginEditor.h"
#include "BinaryData.h"
#include <cmath>

namespace
{
// Shared geometry for drawing and hit-testing the DUB CONTROL buttons.
// Keep LEVEL and RELEASE exactly as in V0.2.0. BOOST grows upward;
// its bottom edge is determined by the unchanged gap below LEVEL.
constexpr float dubSmallX = 1197.0f;
constexpr float dubSmallWidth = 160.0f;
constexpr float dubSmallHeight = 60.8f;
constexpr float dubLevelY = 330.0f;
constexpr float dubReleaseY = 404.0f;
constexpr float dubGap = dubReleaseY - (dubLevelY + dubSmallHeight);
constexpr float dubBoostWidth = 185.0f;
constexpr float dubBoostX = dubSmallX + (dubSmallWidth - dubBoostWidth) * 0.5f;
constexpr float dubBoostY = 234.0f; // visible upper edge of SEND TO ECHO label
constexpr float dubBoostHeight = dubLevelY - dubGap - dubBoostY;
static_assert (dubBoostHeight > dubSmallHeight);

juce::Image asset (const void* data, int bytes)
{
    return juce::ImageCache::getFromMemory (data, bytes);
}
#define DA_IMAGE(name) asset (BinaryData::name##_png, BinaryData::name##_pngSize)
juce::Colour ink (bool dark) { return juce::Colour (dark ? 0xffedece6 : 0xff151515); }
juce::Font daFont (float height, bool bold = false, bool mono = false)
{
    static const auto regular = juce::Typeface::createSystemTypefaceFor (BinaryData::LiberationSansRegular_ttf, BinaryData::LiberationSansRegular_ttfSize);
    static const auto strong = juce::Typeface::createSystemTypefaceFor (BinaryData::LiberationSansBold_ttf, BinaryData::LiberationSansBold_ttfSize);
    static const auto display = juce::Typeface::createSystemTypefaceFor (BinaryData::LiberationMonoRegular_ttf, BinaryData::LiberationMonoRegular_ttfSize);
    return juce::Font (juce::FontOptions (mono ? display : (bold ? strong : regular)).withHeight (height));
}
void caption (juce::Graphics& g, juce::String text, juce::Rectangle<int> r, float size,
              juce::Colour c, bool bold = false, bool mono = false)
{
    g.setColour (c);
    g.setFont (daFont (size, bold, mono));
    g.drawFittedText (text, r, juce::Justification::centred, 1);
}
void section (juce::Graphics& g, const juce::String& text, int x, int y, int width, bool dark)
{
    g.setFont (daFont (23.0f, true));
    g.setColour (ink (dark));
    g.drawText (text, x, y, width, 27, juce::Justification::centredLeft);
    g.setColour (ink (dark).withAlpha (0.50f));
    g.drawHorizontalLine (y + 29, (float) x, (float) (x + width));
}
void button (juce::Graphics& g, juce::Rectangle<float> r, const juce::String& label, bool active, bool pressed)
{
    static const auto off = DA_IMAGE(Button_Off);
    static const auto on = DA_IMAGE(Button_On);
    static const auto down = DA_IMAGE(Button_Pressed);
    g.drawImage (pressed ? down : (active ? on : off), r);
    caption (g, label, r.toNearestInt().withTrimmedTop (8), 17.0f, juce::Colours::white, true);
}
juce::String pct (double v) { return juce::String (juce::roundToInt (v * 100.0)) + "%"; }
juce::String hz (double v)
{
    return v >= 1000.0 ? juce::String (v / 1000.0, 2) + " kHz" : juce::String (juce::roundToInt (v)) + " Hz";
}
}

void TapeMachineLookAndFeel::drawRotarySlider (juce::Graphics& g, int x, int y, int w, int h,
                                                float position, float start, float end, juce::Slider& slider)
{
    static const auto body = DA_IMAGE(Knob_Body);
    static const auto indicator = DA_IMAGE(Knob_Indicator_0deg);
    const float cx = x + w * 0.5f, cy = y + h * 0.5f;
    const float d = (float) juce::jmin (w, h);
    const juce::Rectangle<float> r (cx - d * 0.5f, cy - d * 0.5f, d, d);
    juce::Graphics::ScopedSaveState save (g);
    g.setImageResamplingQuality (juce::Graphics::highResamplingQuality);
    g.setColour (ink (dark).withAlpha (0.66f));
    // Fixed ticks follow the *actual* rotary sweep; division selector has 18 detents.
    const int intervals = slider.getName() == "SYNC DIVISION" ? 17 : 10;
    for (int i = 0; i <= intervals; ++i)
    {
        const float a = start + (end - start) * (float) i / (float) intervals;
        const float outer = d * 0.465f, inner = d * ((i == 0 || i == intervals || i * 2 == intervals) ? 0.395f : 0.425f);
        g.drawLine (cx + std::sin (a) * inner, cy - std::cos (a) * inner,
                    cx + std::sin (a) * outer, cy - std::cos (a) * outer, juce::jmax (0.65f, d / 105.0f));
    }
    g.drawImage (body, r);
    // Only the black index rotates; material and highlights remain stationary.
    g.addTransform (juce::AffineTransform::rotation (start + position * (end - start), cx, cy));
    g.drawImage (indicator, r);
}
AdLSpaceDubEchoAudioProcessorEditor::AdLSpaceDubEchoAudioProcessorEditor (AdLSpaceDubEchoAudioProcessor& p)
    : AudioProcessorEditor (&p), processor (p)
{
    setResizable (true, true);
    setResizeLimits (900, 525, 1920, 1120);
    if (auto* constrainer = getConstrainer())
        constrainer->setFixedAspectRatio ((double) designWidth / designHeight);
    setLookAndFeel (&vintageLookAndFeel);
    setEdition ((bool) processor.getAPVTS().state.getProperty ("uiBlackEdition", false), false);

    auto setupRotary = [this] (juce::Slider& slider, juce::Label& label, const juce::String& name)
    {
        slider.setName (name);
        slider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
        slider.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
        slider.setRotaryParameters (juce::MathConstants<float>::pi * 1.25f, juce::MathConstants<float>::pi * 2.75f, true);
        slider.setTooltip (name + " : drag to adjust, double-click for default");
        slider.setColour (juce::Slider::rotarySliderFillColourId, juce::Colour (0xffe59c45));
        slider.setColour (juce::Slider::rotarySliderOutlineColourId, juce::Colour (0xff393e43));
        slider.setColour (juce::Slider::thumbColourId, juce::Colour (0xfff2d7a5));
        label.setFont (juce::Font (juce::FontOptions (11.0f).withStyle ("Bold")));
        label.setText (name, juce::dontSendNotification);
        label.setJustificationType (juce::Justification::centred);
        addAndMakeVisible (slider);
        label.setVisible (false);
    };

    setupRotary (sendToEcho, sendToEchoLabel, "SEND TO ECHO");
    sendToEcho.setSliderStyle (juce::Slider::LinearHorizontal);
    sendToEcho.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    // Custom metal fader is rendered over children. Slider remains the interactive hit target.
    sendToEcho.setAlpha (1.0f);
    sendToEcho.setTooltip ("SEND TO ECHO : input level to the delay; 100% sends the full input level");
    feedbackThrowButton.setButtonText ({});
    feedbackThrowButton.setTitle ("Feedback Boost");
    feedbackThrowButton.setTooltip ("FEEDBACK BOOST : hold to inject audio and raise feedback to the selected level");
    feedbackThrowButton.setClickingTogglesState (false);
    feedbackThrowButton.setColour (juce::TextButton::buttonColourId, juce::Colours::transparentBlack);
    feedbackThrowButton.setColour (juce::TextButton::buttonOnColourId, juce::Colours::transparentBlack);
    addAndMakeVisible (feedbackThrowButton);
    feedbackThrowButton.setAlpha (1.0f);
    feedbackThrowButton.onStateChange = [this]
    {
        const bool down = feedbackThrowButton.isDown();
        auto* param = processor.getAPVTS().getParameter ("feedbackThrow");
        if (param == nullptr) return;
        if (down && !throwGestureActive)
        {
            param->beginChangeGesture();
            throwGestureActive = true;
            param->setValueNotifyingHost (1.0f);
        }
        if (!down && throwGestureActive)
        {
            param->setValueNotifyingHost (0.0f);
            param->endChangeGesture();
            throwGestureActive = false;
        }
        repaint();
    };
    // APVTS-bound selectors are kept as non-visible state bridges. The visible
    // controls are entirely custom JUCE overlay artwork, never a modified PNG.
    boostLevelSelect.addItemList (juce::StringArray { "98%", "105%", "115%" }, 1);
    boostReleaseSelect.addItemList (juce::StringArray { "50ms", "0.5s", "1s", "3s", "5s", "10s" }, 1);
    boostLevelSelect.setVisible (false);
    boostReleaseSelect.setVisible (false);
    addChildComponent (boostLevelSelect);
    addChildComponent (boostReleaseSelect);
    boostLevelSwitch.setButtonText ({});
    boostReleaseButton.setButtonText ({});
    for (auto* button : { &boostLevelSwitch, &boostReleaseButton })
    {
        button->setColour (juce::TextButton::buttonColourId, juce::Colours::transparentBlack);
        button->setColour (juce::TextButton::buttonOnColourId, juce::Colours::transparentBlack);
        button->setAlpha (1.0f); // hit target only; artwork painted in paintOverChildren
        addAndMakeVisible (*button);
    }
    boostLevelSwitch.setTitle ("Boost Level");
    boostLevelSwitch.setTooltip ("BOOST LEVEL: cycle 98%, 105%, 115%");
    boostReleaseButton.setTitle ("Boost Release");
    boostReleaseButton.setTooltip ("BOOST RELEASE: cycle 50 ms, 500 ms, 1 s, 3 s, 5 s, 10 s");
    boostLevelSwitch.onClick = [this]
    {
        boostLevelSelect.setSelectedId (boostLevelSelect.getSelectedId() % 3 + 1,
                                        juce::sendNotificationSync);
        repaint();
    };
    boostReleaseButton.onClick = [this]
    {
        boostReleaseSelect.setSelectedId (boostReleaseSelect.getSelectedId() % 6 + 1,
                                          juce::sendNotificationSync);
        repaint();
    };
    setupRotary (time, timeLabel, "TIME");
    setupRotary (syncTime, timeLabel, "SYNC DIVISION");
    syncTime.setVisible (false);
    syncToggle.setClickingTogglesState (true);
    syncToggle.setTitle ("Free / Sync");
    syncToggle.setTooltip ("FREE / SYNC: toggle tempo synchronisation");
    syncDisplay.setTitle ("Tempo / Manual BPM");
    syncDisplay.setTooltip ("Click to set fallback / standalone BPM");
    addAndMakeVisible (syncToggle);
    addAndMakeVisible (syncDisplay);
    syncToggle.onClick = [this] { updateSyncControls(); repaint(); };
    syncDisplay.onClick = [this, safe = juce::Component::SafePointer<AdLSpaceDubEchoAudioProcessorEditor> (this)]
    {
        juce::PopupMenu menu;
        for (int bpm = 20; bpm <= 400; bpm += 5)
            menu.addItem (bpm, juce::String (bpm) + " BPM", true,
                          std::abs (processor.getAPVTS().getRawParameterValue ("manualBpm")->load() - bpm) < 0.1f);
        menu.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (&syncDisplay),
            [safe] (int result)
            {
                if (safe != nullptr && result > 0)
                {
                    auto* param = safe->processor.getAPVTS().getParameter ("manualBpm");
                    param->beginChangeGesture();
                    param->setValueNotifyingHost (param->convertTo0to1 ((float) result));
                    param->endChangeGesture();
                }
            });
    };
    setupRotary (feedback, feedbackLabel, "FEEDBACK");
    setupRotary (tone, toneLabel, "TONE");
    setupRotary (drive, driveLabel, "DRIVE");
    setupRotary (modulation, modulationLabel, "MOD DEPTH");
    setupRotary (modulationRate, modulationRateLabel, "MOD RATE");
    setupRotary (stereoWidth, stereoWidthLabel, "WIDTH");
    setupRotary (stereoRate, stereoRateLabel, "PING PONG");
    setupRotary (mix, mixLabel, "DRY / WET");
    setupRotary (tapeAging, tapeAgingLabel, "TAPE AGING");
    setupRotary (oscCharacter, oscCharacterLabel, "OSC CHARACTER");
    setupRotary (lowCut, lowCutLabel, "LOW CUT");
    setupRotary (highCut, highCutLabel, "HIGH CUT");
    setupRotary (lowResonance, lowResonanceLabel, "LOW RES");
    setupRotary (highResonance, highResonanceLabel, "HIGH RES");
    setupRotary (wow, wowLabel, "WOW");
    setupRotary (flutter, flutterLabel, "FLUTTER");
    setupRotary (tapeHiss, tapeHissLabel, "TAPE HISS");
    setupRotary (inputHighPass, inputHighPassLabel, "INPUT HPF");

    dubChaos.setName ("STEREO CHAOS");
    dubChaos.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    dubChaos.setRotaryParameters (juce::MathConstants<float>::pi * 1.25f, juce::MathConstants<float>::pi * 2.75f, true);
    dubChaos.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    dubChaos.setTooltip ("STEREO CHAOS");
    dubChaos.setTextValueSuffix (" %");
    dubChaos.setColour (juce::Slider::thumbColourId, juce::Colour (0xffe7b35d));
    dubChaosLabel.setText ("STEREO CHAOS", juce::dontSendNotification);
    dubChaosLabel.setJustificationType (juce::Justification::centred);
    dubChaosLabel.setFont (juce::Font (juce::FontOptions (11.0f).withStyle ("Bold")));
    dubChaosLabel.setVisible (false);
    addAndMakeVisible (dubChaos);

    auto& state = processor.getAPVTS();
    dubChaosAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (state, "dubChaos", dubChaos);
    sendToEchoAttachment = std::make_unique<Attachment> (state, "sendToEcho", sendToEcho);
    boostLevelAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment> (state, "boostLevel", boostLevelSelect);
    boostReleaseAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment> (state, "boostRelease", boostReleaseSelect);
    timeAttachment = std::make_unique<Attachment> (state, "time", time);
    syncTimeAttachment = std::make_unique<Attachment> (state, "syncDivision", syncTime);
    syncToggleAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (state, "tempoSync", syncToggle);
    updateSyncControls();
    feedbackAttachment = std::make_unique<Attachment> (state, "feedback", feedback);
    toneAttachment = std::make_unique<Attachment> (state, "tone", tone);
    driveAttachment = std::make_unique<Attachment> (state, "drive", drive);
    modulationAttachment = std::make_unique<Attachment> (state, "modulation", modulation);
    modulationRateAttachment = std::make_unique<Attachment> (state, "modRate", modulationRate);
    stereoWidthAttachment = std::make_unique<Attachment> (state, "stereoWidth", stereoWidth);
    stereoRateAttachment = std::make_unique<Attachment> (state, "stereoRate", stereoRate);
    mixAttachment = std::make_unique<Attachment> (state, "mix", mix);
    tapeAgingAttachment = std::make_unique<Attachment> (state, "tapeAging", tapeAging);
    oscCharacterAttachment = std::make_unique<Attachment> (state, "oscCharacter", oscCharacter);
    lowCutAttachment = std::make_unique<Attachment> (state, "lowCut", lowCut);
    highCutAttachment = std::make_unique<Attachment> (state, "highCut", highCut);
    lowResonanceAttachment = std::make_unique<Attachment> (state, "lowResonance", lowResonance);
    highResonanceAttachment = std::make_unique<Attachment> (state, "highResonance", highResonance);
    wowAttachment = std::make_unique<Attachment> (state, "wow", wow);
    flutterAttachment = std::make_unique<Attachment> (state, "flutter", flutter);
    tapeHissAttachment = std::make_unique<Attachment> (state, "tapeHiss", tapeHiss);
    inputHighPassAttachment = std::make_unique<Attachment> (state, "inputHighPass", inputHighPass);
    setSize (900, 525);
    resized();
    startTimerHz (30);
}

AdLSpaceDubEchoAudioProcessorEditor::~AdLSpaceDubEchoAudioProcessorEditor()
{
    stopTimer();
    if (throwGestureActive)
    {
        if (auto* param = processor.getAPVTS().getParameter ("feedbackThrow"))
        {
            param->setValueNotifyingHost (0.0f);
            param->endChangeGesture();
        }
        throwGestureActive = false;
    }
    setLookAndFeel (nullptr);
}

void AdLSpaceDubEchoAudioProcessorEditor::mouseDown (const juce::MouseEvent& event)
{
    // Bare faceplate only: do not intercept host/parameter gestures on controls.
    if (!event.mods.isPopupMenu())
    {
        juce::AudioProcessorEditor::mouseDown (event);
        return;
    }

    juce::PopupMenu menu;
    menu.addSectionHeader ("Appearance");
    menu.addItem (1, "White Edition", true, !blackEdition);
    menu.addItem (2, "Black Edition", true, blackEdition);
    const auto position = event.getScreenPosition();
    const auto options = juce::PopupMenu::Options().withTargetScreenArea (
        juce::Rectangle<int> (position.x, position.y, 1, 1));
    const auto safe = juce::Component::SafePointer<AdLSpaceDubEchoAudioProcessorEditor> (this);
    menu.showMenuAsync (options, [safe] (int selection)
    {
        if (safe != nullptr && (selection == 1 || selection == 2))
            safe->setEdition (selection == 2, true);
    });
}

void AdLSpaceDubEchoAudioProcessorEditor::setEdition (bool black, bool persist)
{
    blackEdition = black;
    vintageLookAndFeel.dark = black;
    if (persist)
        processor.getAPVTS().state.setProperty ("uiBlackEdition", black, nullptr);
    repaint();
    for (int i = 0; i < getNumChildComponents(); ++i)
        getChildComponent (i)->repaint();
}

void AdLSpaceDubEchoAudioProcessorEditor::paint (juce::Graphics& g)
{
    juce::Graphics::ScopedSaveState save (g);
    g.addTransform (juce::AffineTransform::scale ((float) getWidth() / designWidth));
    static const auto white = DA_IMAGE(Aluminium_White_tile);
    static const auto black = DA_IMAGE(Aluminium_Black_tile);
    static const auto left = DA_IMAGE(Sapele_Left);
    static const auto right = DA_IMAGE(Sapele_Right);
    static const auto brandW = DA_IMAGE(SpaceDubEcho_White);
    static const auto brandB = DA_IMAGE(SpaceDubEcho_Black);
    static const auto meter = DA_IMAGE(Meter_Fixed);
    g.fillAll (blackEdition ? juce::Colour (0xff222222) : juce::Colour (0xffd5d4ce));
    {
        juce::Graphics::ScopedSaveState clip (g);
        g.reduceClipRegion (28, 0, designWidth - 56, designHeight);
        for (int y = 0; y < designHeight; y += 256)
            for (int x = 28; x < designWidth - 28; x += 512)
                g.drawImage (blackEdition ? black : white, juce::Rectangle<float> ((float)x, (float)y, 512, 256));
    }
    g.drawImage (left, juce::Rectangle<float> (0, 0, 28, designHeight));
    g.drawImage (right, juce::Rectangle<float> (designWidth - 28, 0, 28, designHeight));
    g.drawImage (blackEdition ? brandB : brandW, juce::Rectangle<float> (52, 18, 400, 108));
    caption (g, juce::String ("V") + JucePlugin_VersionString, {460, 91, 100, 25}, 19.0f, ink (blackEdition));
    constexpr float mx = 1084.0f, my = 12.0f, mw = 304.0f, ms = mw / 443.0f;
    g.drawImage (meter, juce::Rectangle<float> (mx, my, mw, 207.0f * ms));
    // Original RMS law and original meter-local geometry.
    const float db = juce::Decibels::gainToDecibels (juce::jmax (vuDisplay, 0.000001f), -90.0f) + 18.0f;
    const float t = juce::jlimit (0.0f, 1.0f, (db + 24.0f) / 27.0f);
    const float angle = -1.40f + 2.80f * t;
    const float px = mx + 221.0f * ms, py = my + 192.0f * ms;
    g.setColour (juce::Colour (0xff2b2119));
    g.drawLine (px, py, px + std::sin (angle) * 120.0f * ms, py - std::cos (angle) * 120.0f * ms, 1.65f * ms);
    section (g, "ECHO ENGINE", 60, 164, 430, blackEdition);
    section (g, "TAPE MACHINE", 510, 164, 415, blackEdition);
    section (g, "DUB CONTROL", 945, 164, 435, blackEdition);
    section (g, "FILTERS AND RESONANCE", 60, 497, 535, blackEdition);
    section (g, "MODULATION", 615, 497, 295, blackEdition);
    section (g, "STEREO AND SPACE", 930, 497, 450, blackEdition);
}

void AdLSpaceDubEchoAudioProcessorEditor::drawKnobCaption (juce::Graphics& g, const juce::Slider& slider,
    const juce::String& name, const juce::String& value, float cx, float cy, float d) const
{
    if (!slider.isVisible()) return;
    const int top = juce::roundToInt (cy + d * 0.5f);
    const int x = juce::roundToInt (cx - 72.0f);
    caption (g, name, {x, top, 144, 23}, 20.0f, ink (blackEdition), true);
    caption (g, value, {x, top + 23, 144, 22}, 18.0f, ink (blackEdition));
}

void AdLSpaceDubEchoAudioProcessorEditor::paintOverChildren (juce::Graphics& g)
{
    juce::Graphics::ScopedSaveState save (g);
    g.addTransform (juce::AffineTransform::scale ((float) getWidth() / designWidth));
    const auto c = ink (blackEdition);
    const bool synced = processor.getAPVTS().getRawParameterValue ("tempoSync")->load() > 0.5f;
    const auto divisions = processor.divisionNames();
    const auto division = divisions[juce::jlimit (0, divisions.size()-1, (int) syncTime.getValue())];
    const auto timeText = synced ? division : juce::String (juce::roundToInt (time.getValue())) + " ms";
    static const auto vfd = DA_IMAGE(VFD_Compact);
    static const auto trackW = DA_IMAGE(Fader_Track_White);
    static const auto trackB = DA_IMAGE(Fader_Track_Black);
    static const auto handle = DA_IMAGE(Fader_Handle);
    g.drawImage (vfd, juce::Rectangle<float> (207, 204, 132, 89.375f));
    const auto cyan = juce::Colour (0xff45dce0);
    caption (g, synced ? "SYNC" : "FREE", {215, 210, 116, 22}, 18, cyan, false, true);
    caption (g, timeText, {215, 231, 116, 28}, 23, cyan, true, true);
    caption (g, juce::String (processor.getTempo(), 1) + " BPM", {215, 260, 116, 22}, 16, cyan, false, true);
    button (g, {207, 297, 132, 50.16f}, synced ? "SYNC" : "FREE", synced, syncToggle.isDown());

    auto knob = [this, &g] (const juce::Slider& s, const char* name, juce::String value, float x, float y, float d)
    { drawKnobCaption (g, s, name, value, x, y, d); };
    knob (inputHighPass, "INPUT HPF", hz(inputHighPass.getValue()), 127, 247, 94);
    knob (time, "TIME", timeText, 418, 247, 94);
    knob (syncTime, "TIME", timeText, 418, 247, 94);
    knob (mix, "DRY / WET", pct(mix.getValue()), 127, 397, 94);
    knob (feedback, "FEEDBACK", pct(feedback.getValue()), 273, 397, 94);
    knob (tone, "TONE", pct(tone.getValue()), 418, 397, 94);
    knob (drive, "DRIVE", pct(drive.getValue()), 648, 247, 94);
    knob (tapeAging, "TAPE AGING", pct(tapeAging.getValue()), 786, 247, 94);
    knob (wow, "WOW", pct(wow.getValue()), 579, 397, 94);
    knob (flutter, "FLUTTER", pct(flutter.getValue()), 717, 397, 94);
    knob (tapeHiss, "TAPE HISS", pct(tapeHiss.getValue()), 855, 397, 94);
    knob (lowCut, "LOW CUT", hz(lowCut.getValue()), 142, 580, 92);
    knob (highCut, "HIGH CUT", hz(highCut.getValue()), 302, 580, 92);
    knob (lowResonance, "LOW RES", pct(lowResonance.getValue()), 142, 723, 92);
    knob (highResonance, "HIGH RES", pct(highResonance.getValue()), 302, 723, 92);
    knob (oscCharacter, "OSC CHARACTER", pct(oscCharacter.getValue()), 501, 663, 132);
    knob (modulation, "MOD DEPTH", juce::String (modulation.getValue() * 30.0, 1) + " ms", 685, 663, 120);
    knob (modulationRate, "MOD RATE", juce::String (modulationRate.getValue(), 2) + " Hz", 833, 663, 120);
    knob (stereoWidth, "WIDTH", pct(stereoWidth.getValue()), 1000, 663, 120);
    knob (stereoRate, "PING PONG", pct((stereoRate.getValue() - 0.01) / 2.99), 1155, 663, 120);
    knob (dubChaos, "CHAOS", pct(dubChaos.getValue()), 1310, 663, 120);

    caption (g, "SEND TO ECHO", {948, 229, 200, 28}, 20, c, true);
    g.drawImage (blackEdition ? trackB : trackW, juce::Rectangle<float> (956, 269, 184, 33.22f));
    const float pos = (float) sendToEcho.valueToProportionOfLength (sendToEcho.getValue());
    g.drawImage (handle, juce::Rectangle<float> (956 + 10 + 164 * pos - 13, 260, 26, 35.45f));
    caption (g, pct(sendToEcho.getValue()), {948, 310, 200, 23}, 18, c);
    const bool pressed = processor.getAPVTS().getRawParameterValue ("feedbackThrow")->load() > 0.5f;
    button (g, {dubBoostX, dubBoostY, dubBoostWidth, dubBoostHeight}, "FDBK BOOST", pressed, feedbackThrowButton.isDown());

    const int level = juce::jlimit (0, 2, (int) processor.getAPVTS().getRawParameterValue ("boostLevel")->load());
    const int release = juce::jlimit (0, 5, (int) processor.getAPVTS().getRawParameterValue ("boostRelease")->load());
    const juce::StringArray levels { "98%", "105%", "115%" };
    const juce::StringArray releases { "0.05", "0.5", "1", "3", "5", "10" };
    caption (g, "LEVEL", {946, 340, 240, 25}, 20, c, true);
    caption (g, "RELEASE (s)", {946, 414, 240, 25}, 20, c, true);
    button (g, {dubSmallX, dubLevelY, dubSmallWidth, dubSmallHeight}, levels[level], true, boostLevelSwitch.isDown());
    button (g, {dubSmallX, dubReleaseY, dubSmallWidth, dubSmallHeight}, releases[release] + " s", true, boostReleaseButton.isDown());
    caption (g, "98 / 105 / 115 %", {946, 372, 240, 22}, 16, c);
    caption (g, "0.05 / 0.5 / 1 / 3 / 5 / 10", {946, 446, 240, 22}, 16, c);
}
void AdLSpaceDubEchoAudioProcessorEditor::updateSyncControls()
{
    const bool synced = processor.getAPVTS().getRawParameterValue ("tempoSync")->load() > 0.5f;
    time.setVisible (!synced);
    syncTime.setVisible (synced);
    syncDisplay.setTooltip ("Tempo: " + juce::String (processor.getTempo(), 1) + " BPM. Click to set fallback / standalone BPM.");
}
void AdLSpaceDubEchoAudioProcessorEditor::timerCallback()
{
    updateSyncControls();
    const bool restoredEdition = (bool) processor.getAPVTS().state.getProperty ("uiBlackEdition", false);
    if (restoredEdition != blackEdition) setEdition (restoredEdition, false);
    const float level=processor.getOutputVuLevel();
    vuDisplay+=(level>vuDisplay?0.13f:0.055f)*(level-vuDisplay);
    repaint();
}
void AdLSpaceDubEchoAudioProcessorEditor::resized()
{
    const float scale = (float) getWidth() / designWidth;
    auto rect = [scale] (float x, float y, float w, float h)
    { return juce::Rectangle<float> (x*scale, y*scale, w*scale, h*scale).toNearestInt(); };
    auto place = [&rect] (juce::Slider& s, float x, float y, float d)
    { s.setBounds (rect (x-d/2, y-d/2, d, d)); };
    syncDisplay.setBounds (rect (207, 204, 132, 89.375f));
    syncToggle.setBounds (rect (207, 297, 132, 50.16f));
    place (inputHighPass, 127, 247, 94);
    place (time, 418, 247, 94);
    place (syncTime, 418, 247, 94);
    place (mix, 127, 397, 94);
    place (feedback, 273, 397, 94);
    place (tone, 418, 397, 94);
    place (drive, 648, 247, 94);
    place (tapeAging, 786, 247, 94);
    place (wow, 579, 397, 94);
    place (flutter, 717, 397, 94);
    place (tapeHiss, 855, 397, 94);
    sendToEcho.setBounds (rect (956, 255, 184, 54));
    feedbackThrowButton.setBounds (rect (dubBoostX, dubBoostY, dubBoostWidth, dubBoostHeight));
    boostLevelSwitch.setBounds (rect (dubSmallX, dubLevelY, dubSmallWidth, dubSmallHeight));
    boostReleaseButton.setBounds (rect (dubSmallX, dubReleaseY, dubSmallWidth, dubSmallHeight));
    place (lowCut, 142, 580, 92);
    place (highCut, 302, 580, 92);
    place (lowResonance, 142, 723, 92);
    place (highResonance, 302, 723, 92);
    place (oscCharacter, 501, 663, 132);
    place (modulation, 685, 663, 120);
    place (modulationRate, 833, 663, 120);
    place (stereoWidth, 1000, 663, 120);
    place (stereoRate, 1155, 663, 120);
    place (dubChaos, 1310, 663, 120);
}
