#include "PluginProcessor.h"
#include "PluginEditor.h"

#include "juce_core/juce_core.h"

TEST_CASE ("Boot performance")
{
    BENCHMARK_ADVANCED ("Processor constructor")
    (Catch::Benchmark::Chronometer meter)
    {
        std::vector<Catch::Benchmark::storage_for<PluginProcessor>> storage (size_t (meter.runs()));
        meter.measure ([&] (int i) { storage[(size_t) i].construct(); });
    };

    BENCHMARK_ADVANCED ("Processor destructor")
    (Catch::Benchmark::Chronometer meter)
    {
        std::vector<Catch::Benchmark::destructable_object<PluginProcessor>> storage (size_t (meter.runs()));
        for (auto& s : storage)
            s.construct();
        meter.measure ([&] (int i) { storage[(size_t) i].destruct(); });
    };

    BENCHMARK_ADVANCED ("Editor open and close")
    (Catch::Benchmark::Chronometer meter)
    {
        PluginProcessor plugin;

        // due to complex construction logic of the editor, let's measure open/close together
        meter.measure ([&] (int /* i */) {
            auto editor = plugin.createEditorIfNeeded();
            plugin.editorBeingDeleted (editor);
            delete editor;
            return plugin.getActiveEditor();
        });
    };

 }

TEST_CASE ("Alogorithm Steps")
{

    BENCHMARK_ADVANCED("get forces")
    (Catch::Benchmark::Chronometer meter)
    {
        auto xml = R"(<?xml version="1.0" encoding="UTF-8"?>

<state>
  <mapping>
    <current-state>
      <position x="0.0" y="0.0" z="0.0"/>
      <plugins>
        <plugin path="C:\Program Files\Common Files\VST3\Bitspeek.vst3">
          <params param_0="1.0" param_1="1.0" param_2="0.9999999403953552" param_3="0.1926185041666031"
                  param_4="0.4999999701976776" param_5="0.4999999701976776" param_6="0.0"
                  param_7="0.0" param_8="0.9999999403953552" param_9="0.8874924778938293"/>
        </plugin>
      </plugins>
    </current-state>
    <map-positions>
      <map-point>
        <position x="0.6153846383094788" y="0.75" z="0.7243589758872986"/>
        <plugins>
          <plugin path="C:\Program Files\Common Files\VST3\Bitspeek.vst3">
            <params param_0="0.6666666865348816" param_1="1.0" param_2="1.0" param_3="0.0"
                    param_4="0.5" param_5="0.5" param_6="0.0" param_7="0.0" param_8="1.0"
                    param_9="0.0"/>
          </plugin>
        </plugins>
      </map-point>
      <map-point>
        <position x="0.0" y="0.4871794879436493" z="0.0"/>
        <plugins>
          <plugin path="C:\Program Files\Common Files\VST3\Bitspeek.vst3">
            <params param_0="0.3333333432674408" param_1="0.0" param_2="1.0" param_3="0.0"
                    param_4="0.5" param_5="0.5" param_6="0.0" param_7="0.0" param_8="1.0"
                    param_9="1.0"/>
          </plugin>
        </plugins>
      </map-point>
      <map-point>
        <position x="0.692307710647583" y="0.3974359035491943" z="0.467948704957962"/>
        <plugins>
          <plugin path="C:\Program Files\Common Files\VST3\Bitspeek.vst3">
            <params param_0="0.6666666865348816" param_1="0.0" param_2="1.0" param_3="1.0"
                    param_4="0.5" param_5="0.5" param_6="0.0" param_7="0.0" param_8="1.0"
                    param_9="1.0"/>
          </plugin>
        </plugins>
      </map-point>
      <map-point>
        <position x="0.0" y="0.0" z="0.0"/>
        <plugins>
          <plugin path="C:\Program Files\Common Files\VST3\Bitspeek.vst3">
            <params param_0="1.0" param_1="1.0" param_2="0.9999999403953552" param_3="0.1926185041666031"
                    param_4="0.4999999701976776" param_5="0.4999999701976776" param_6="0.0"
                    param_7="0.0" param_8="0.9999999403953552" param_9="0.8874924778938293"/>
          </plugin>
        </plugins>
      </map-point>
    </map-positions>
  </mapping>
</state>
)";
        PluginProcessor testPlugin;
        auto element = juce::XmlDocument::parse(xml);
        testPlugin.prepareToPlay(44100, 1024);
        testPlugin.getMappingCenter()->importFromXml(*element);
        auto buffer = juce::AudioBuffer<float>(2, 1024);
        auto midiBuffer = juce::MidiBuffer();
        for (int i = 0; i < buffer.getNumSamples(); ++i) {
            buffer.setSample(0, i, 0.5);
        }
        testPlugin.processBlock(buffer, midiBuffer);

        testPlugin.getMappingCenter()->inputEnabled = true;

        auto random = juce::Random();
        meter.measure ([&] (int /* i */) {
            testPlugin.getMappingCenter()->getForces({random.nextFloat(), random.nextFloat(), random.nextFloat()});
        });
    };

    BENCHMARK_ADVANCED("import xml")
    (Catch::Benchmark::Chronometer meter)
    {
        auto xml = R"(<?xml version="1.0" encoding="UTF-8"?>

<state>
  <mapping>
    <current-state>
      <position x="0.0" y="0.0" z="0.0"/>
      <plugins>
        <plugin path="C:\Program Files\Common Files\VST3\Bitspeek.vst3">
          <params param_0="1.0" param_1="1.0" param_2="0.9999999403953552" param_3="0.1926185041666031"
                  param_4="0.4999999701976776" param_5="0.4999999701976776" param_6="0.0"
                  param_7="0.0" param_8="0.9999999403953552" param_9="0.8874924778938293"/>
        </plugin>
      </plugins>
    </current-state>
    <map-positions>
      <map-point>
        <position x="0.6153846383094788" y="0.75" z="0.7243589758872986"/>
        <plugins>
          <plugin path="C:\Program Files\Common Files\VST3\Bitspeek.vst3">
            <params param_0="0.6666666865348816" param_1="1.0" param_2="1.0" param_3="0.0"
                    param_4="0.5" param_5="0.5" param_6="0.0" param_7="0.0" param_8="1.0"
                    param_9="0.0"/>
          </plugin>
        </plugins>
      </map-point>
      <map-point>
        <position x="0.0" y="0.4871794879436493" z="0.0"/>
        <plugins>
          <plugin path="C:\Program Files\Common Files\VST3\Bitspeek.vst3">
            <params param_0="0.3333333432674408" param_1="0.0" param_2="1.0" param_3="0.0"
                    param_4="0.5" param_5="0.5" param_6="0.0" param_7="0.0" param_8="1.0"
                    param_9="1.0"/>
          </plugin>
        </plugins>
      </map-point>
      <map-point>
        <position x="0.692307710647583" y="0.3974359035491943" z="0.467948704957962"/>
        <plugins>
          <plugin path="C:\Program Files\Common Files\VST3\Bitspeek.vst3">
            <params param_0="0.6666666865348816" param_1="0.0" param_2="1.0" param_3="1.0"
                    param_4="0.5" param_5="0.5" param_6="0.0" param_7="0.0" param_8="1.0"
                    param_9="1.0"/>
          </plugin>
        </plugins>
      </map-point>
      <map-point>
        <position x="0.0" y="0.0" z="0.0"/>
        <plugins>
          <plugin path="C:\Program Files\Common Files\VST3\Bitspeek.vst3">
            <params param_0="1.0" param_1="1.0" param_2="0.9999999403953552" param_3="0.1926185041666031"
                    param_4="0.4999999701976776" param_5="0.4999999701976776" param_6="0.0"
                    param_7="0.0" param_8="0.9999999403953552" param_9="0.8874924778938293"/>
          </plugin>
        </plugins>
      </map-point>
    </map-positions>
  </mapping>
</state>
)";
        PluginProcessor testPlugin;
        auto element = juce::XmlDocument::parse(xml);
        testPlugin.prepareToPlay(44100, 1024);
        meter.measure([&] (int)
        {
            testPlugin.getMappingCenter()->importFromXml(*element);
        });
    };
}