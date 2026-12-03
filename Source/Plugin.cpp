#include <juce_audio_utils/juce_audio_utils.h>
#include <juce_gui_extra/juce_gui_extra.h>
#include "BinaryData.h"

using Web = juce::WebBrowserComponent;

class Editor : public juce::AudioProcessorEditor
{
public:
    explicit Editor (juce::AudioProcessor& p) : AudioProcessorEditor (p), web (options())
    {
        addAndMakeVisible (web);
        setResizable (true, true);
        setSize (480, 640);
        web.goToURL (Web::getResourceProviderRoot());
    }
    void resized() override { web.setBounds (getLocalBounds()); }

private:
    Web::Options options()
    {
        return Web::Options()
            .withBackend (Web::Options::Backend::webview2)
            .withWinWebView2Options (Web::Options::WinWebView2()
                .withUserDataFolder (juce::File::getSpecialLocation (juce::File::tempDirectory)
                                         .getChildFile ("RekeyerWebView")))
            .withNativeIntegrationEnabled()
            .withEventListener ("saveMidi", [this] (const juce::var& v) { save (v); })
            .withResourceProvider ([] (const juce::String& path) -> std::optional<Web::Resource>
            {
                if (path != "/" && path != "/index.html")
                    return std::nullopt;
                auto* begin = reinterpret_cast<const std::byte*> (BinaryData::index_html);
                return Web::Resource { { begin, begin + BinaryData::index_htmlSize }, "text/html" };
            });
    }

    void save (const juce::var& v)
    {
        juce::MemoryOutputStream bytes;
        if (! juce::Base64::convertFromBase64 (bytes, v["data"].toString()))
            return;
        auto block = bytes.getMemoryBlock();
        auto start = juce::File::getSpecialLocation (juce::File::userDocumentsDirectory)
                         .getChildFile (juce::File::createLegalFileName (v["name"].toString()));
        chooser = std::make_unique<juce::FileChooser> ("Save MIDI", start, "*.mid");
        chooser->launchAsync (juce::FileBrowserComponent::saveMode
                                  | juce::FileBrowserComponent::canSelectFiles
                                  | juce::FileBrowserComponent::warnAboutOverwriting,
                              [block] (const juce::FileChooser& c)
                              {
                                  if (c.getResult() != juce::File())
                                      c.getResult().replaceWithData (block.getData(), block.getSize());
                              });
    }

    std::unique_ptr<juce::FileChooser> chooser;
    Web web;
};

// Passes audio straight through; all the work happens in the editor window.
class Rekeyer : public juce::AudioProcessor
{
public:
    Rekeyer() : AudioProcessor (BusesProperties()
                    .withInput ("Input", juce::AudioChannelSet::stereo(), true)
                    .withOutput ("Output", juce::AudioChannelSet::stereo(), true)) {}
    const juce::String getName() const override { return "Rekeyer"; }
    void prepareToPlay (double, int) override {}
    void releaseResources() override {}
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override {}
    juce::AudioProcessorEditor* createEditor() override { return new Editor (*this); }
    bool hasEditor() const override { return true; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    double getTailLengthSeconds() const override { return 0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}
    void getStateInformation (juce::MemoryBlock&) override {}
    void setStateInformation (const void*, int) override {}
};

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new Rekeyer(); }
