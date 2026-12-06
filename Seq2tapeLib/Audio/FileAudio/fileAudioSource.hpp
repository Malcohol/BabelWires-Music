/**
 * Factories for creating AudioSources corresponding to sound formats.
 *
 * (C) 2021 Malcolm Tyrrell
 * 
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#pragma once

#include <Domains/Music/Seq2tapeLib/seq2tapeLibExport.hpp>

#include <Seq2tapeLib/Audio/audioSource.hpp>

#include <BaseLib/Result/result.hpp>

#include <memory>
#include <string>

namespace babelwires {

    class SEQ2TAPELIB_API FileAudioSource : public AudioSource {
      public:
        // Defined where Impl is complete, like the destructor.
        FileAudioSource(FileAudioSource&&);
        FileAudioSource& operator=(FileAudioSource&&);

        static ResultT<FileAudioSource> open(const char* fileName);

        virtual ~FileAudioSource();

        virtual int getNumChannels() const override;

        virtual Duration getFrequency() const override;

        virtual unsigned long getMoreAudioData(AudioSample* buffer, unsigned long bufSize) override;

      private:
        struct Impl;
        FileAudioSource(std::unique_ptr<Impl> impl);

      private:
        std::unique_ptr<Impl> m_impl;
    };

} // namespace babelwires
