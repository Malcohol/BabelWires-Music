#include <gtest/gtest.h>

#include <Seq2tapeLib/Audio/FileAudio/fileAudioDest.hpp>
#include <Seq2tapeLib/Audio/FileAudio/fileAudioSource.hpp>

#include <BaseLib/Identifiers/identifierRegistry.hpp>

#include <Tests/TestUtils/tempFilePath.hpp>
#include <Tests/TestUtils/testLog.hpp>

#include <array>
#include <filesystem>
#include <random>
#include <string>
#include <utility>

TEST(FileAudioSourceTest, moveOperationsTransferAudioSource) {
    testUtils::TestLog log;
    babelwires::IdentifierRegistryScope identifierRegistry;
    const std::string fileName =
        "BabelWires_FileAudioSourceMove_" + std::to_string(std::random_device{}()) + ".wav";
    ASSERT_FALSE(std::filesystem::exists(std::filesystem::temp_directory_path() / fileName));
    testUtils::TempFilePath filePath(fileName);

    constexpr std::array<babelwires::AudioSample, 3> samples{0.25f, -0.5f, 0.75f};
    constexpr babelwires::AudioSample pcm16Step = 1.0f / 32768.0f;
    {
        babelwires::FileAudioDestRegistry registry;
        auto dest = registry.createFileAudioDest(filePath.m_asString.c_str(), 1);
        ASSERT_TRUE(dest);
        ASSERT_EQ((*dest)->writeMoreAudioData(samples.data(), static_cast<unsigned long>(samples.size())), samples.size());
    }

    auto first = babelwires::FileAudioSource::open(filePath.m_asString.c_str());
    auto second = babelwires::FileAudioSource::open(filePath.m_asString.c_str());
    ASSERT_TRUE(first);
    ASSERT_TRUE(second);

    babelwires::AudioSample firstSample{};
    ASSERT_EQ(first->getMoreAudioData(&firstSample, 1), 1);
    EXPECT_NEAR(firstSample, samples[0], pcm16Step);

    babelwires::FileAudioSource source(std::move(*first));
    babelwires::FileAudioSource dest(std::move(*second));
    dest = std::move(source);

    EXPECT_EQ(dest.getNumChannels(), 1);
    EXPECT_EQ(dest.getFrequency(), 44100);
    std::array<babelwires::AudioSample, samples.size() - 1> readSamples{};
    ASSERT_EQ(dest.getMoreAudioData(readSamples.data(), static_cast<unsigned long>(readSamples.size())), readSamples.size());
    for (std::size_t i = 0; i < readSamples.size(); ++i) {
        EXPECT_NEAR(readSamples[i], samples[i + 1], pcm16Step);
    }
}
