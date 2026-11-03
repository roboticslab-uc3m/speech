// -*- mode:C++; tab-width:4; c-basic-offset:4; indent-tabs-mode:nil -*-

#include "PiperSynthesizer.hpp"

#include <algorithm> // std::find_if
#include <cmath> // std::max
#include <cstdint>

#include <vector>

#include <yarp/conf/version.h>

#include <yarp/os/LogStream.h>

#include "LogComponent.hpp"

// ------------------- ISpeechSynthesizer Related ------------------------------------

yarp::dev::ReturnValue PiperSynthesizer::setLanguage(const std::string & language)
{
    const auto name = toLowerCase(language);

    auto it = std::find_if(storage.begin(), storage.end(), [&name](const auto & entry) {
        return entry.second.language == name || entry.second.code == name;
    });

    if (it != storage.end())
    {
        current_model = &it->second;
        yCInfo(PIPER) << "Setting language to:" << name;
        loadCurrentModel();
        return yarp::dev::ReturnValue_ok;
    }
    else
    {
        yCError(PIPER) << "Language not found:" << name;
#if YARP_VERSION_COMPARE(>=, 4, 0, 0)
        return yarp::dev::ReturnValue_error_method_failed;
#else
        return yarp::dev::ReturnValue::return_code::return_value_error_method_failed;
#endif
    }
}

// -----------------------------------------------------------------------------

yarp::dev::ReturnValue PiperSynthesizer::getLanguage(std::string & language)
{
    if (synth)
    {
        language = current_model->language;
        return yarp::dev::ReturnValue_ok;
    }
    else
    {
        yCError(PIPER) << "Synthesizer not initialized";
#if YARP_VERSION_COMPARE(>=, 4, 0, 0)
        return yarp::dev::ReturnValue_error_not_ready;
#else
        return yarp::dev::ReturnValue::return_code::return_value_error_not_ready;
#endif
    }
}

// -----------------------------------------------------------------------------

yarp::dev::ReturnValue PiperSynthesizer::setVoice(const std::string & voice_name)
{
    const auto name = toLowerCase(voice_name);

    auto it = std::find_if(storage.begin(), storage.end(), [&name](const auto & entry) {
        return entry.second.dataset == name;
    });

    if (it != storage.end())
    {
        current_model = &it->second;
        yCInfo(PIPER) << "Setting voice to:" << name;
        loadCurrentModel();
        return yarp::dev::ReturnValue_ok;
    }
    else
    {
        yCError(PIPER) << "Voice not found:" << name;
#if YARP_VERSION_COMPARE(>=, 4, 0, 0)
        return yarp::dev::ReturnValue_error_method_failed;
#else
        return yarp::dev::ReturnValue::return_code::return_value_error_method_failed;
#endif
    }
}

// -----------------------------------------------------------------------------

yarp::dev::ReturnValue PiperSynthesizer::getVoice(std::string & voice_name)
{
    if (synth)
    {
        voice_name = current_model->dataset;
        return yarp::dev::ReturnValue_ok;
    }
    else
    {
        yCError(PIPER) << "Synthesizer not initialized";
#if YARP_VERSION_COMPARE(>=, 4, 0, 0)
        return yarp::dev::ReturnValue_error_not_ready;
#else
        return yarp::dev::ReturnValue::return_code::return_value_error_not_ready;
#endif
    }
}

// -----------------------------------------------------------------------------

#if YARP_VERSION_COMPARE(>=, 4, 1, 0) || defined(YARP_NEXT)
yarp::dev::ReturnValue PiperSynthesizer::getAvailableVoices(yarp::sig::VectorOfString & available_voices)
{
    available_voices.clear();

    for (const auto & [name, entry] : storage)
    {
        available_voices.push_back(entry.code + '-' + entry.language + '-' + entry.dataset);
    }

    return yarp::dev::ReturnValue_ok;
}
#endif

// -----------------------------------------------------------------------------

yarp::dev::ReturnValue PiperSynthesizer::setSpeed(double speed)
{
    if (synth)
    {
        speed = std::max(speed, 0.0); // ensure speed is non-negative
        options.length_scale = 1.0 / speed;
        yCInfo(PIPER) << "Setting speed to:" << speed;
        return yarp::dev::ReturnValue_ok;
    }
    else
    {
        yCError(PIPER) << "Synthesizer not initialized";
#if YARP_VERSION_COMPARE(>=, 4, 0, 0)
        return yarp::dev::ReturnValue_error_not_ready;
#else
        return yarp::dev::ReturnValue::return_code::return_value_error_not_ready;
#endif
    }
}

// -----------------------------------------------------------------------------

yarp::dev::ReturnValue PiperSynthesizer::getSpeed(double & speed)
{
    if (synth)
    {
        speed = 1.0 / options.length_scale;
        return yarp::dev::ReturnValue_ok;
    }
    else
    {
        yCError(PIPER) << "Synthesizer not initialized";
#if YARP_VERSION_COMPARE(>=, 4, 0, 0)
        return yarp::dev::ReturnValue_error_not_ready;
#else
        return yarp::dev::ReturnValue::return_code::return_value_error_not_ready;
#endif
    }
}

// -----------------------------------------------------------------------------

yarp::dev::ReturnValue PiperSynthesizer::setPitch(double pitch)
{
#if YARP_VERSION_COMPARE(>=, 4, 0, 0)
    return yarp::dev::ReturnValue_error_not_implemented_by_device;
#else
    return yarp::dev::ReturnValue::return_code::return_value_error_not_implemented_by_device;
#endif
}

// -----------------------------------------------------------------------------

yarp::dev::ReturnValue PiperSynthesizer::getPitch(double & pitch)
{
#if YARP_VERSION_COMPARE(>=, 4, 0, 0)
    return yarp::dev::ReturnValue_error_not_implemented_by_device;
#else
    return yarp::dev::ReturnValue::return_code::return_value_error_not_implemented_by_device;
#endif
}

// -----------------------------------------------------------------------------

yarp::dev::ReturnValue PiperSynthesizer::synthesize(const std::string & text, yarp::sig::Sound & sound)
{
    if (!synth)
    {
        yCError(PIPER) << "Synthesizer not initialized";
#if YARP_VERSION_COMPARE(>=, 4, 0, 0)
        return yarp::dev::ReturnValue_error_not_ready;
#else
        return yarp::dev::ReturnValue::return_code::return_value_error_not_ready;
#endif
    }

    yCInfo(PIPER) << "Synthesizing:" << text;

    int ret = ::piper_synthesize_start(synth, text.c_str(), &options);

    if (ret != PIPER_OK)
    {
        yCError(PIPER) << "Failed to start synthesis:" << ret;
#if YARP_VERSION_COMPARE(>=, 4, 0, 0)
        return yarp::dev::ReturnValue_error_method_failed;
#else
        return yarp::dev::ReturnValue::return_code::return_value_error_method_failed;
#endif
    }

    piper_audio_chunk chunk;

    while ((ret = ::piper_synthesize_next(synth, &chunk)) != PIPER_DONE)
    {
        if (ret != PIPER_OK)
        {
            yCError(PIPER) << "Failed to synthesize next chunk:" << ret;
#if YARP_VERSION_COMPARE(>=, 4, 0, 0)
            return yarp::dev::ReturnValue_error_method_failed;
#else
            return yarp::dev::ReturnValue::return_code::return_value_error_method_failed;
#endif
        }

        yarp::sig::Sound subSound;
        subSound.resize(chunk.num_samples);
        subSound.setFrequency(chunk.sample_rate);

        for (auto i = 0; i < chunk.num_samples; ++i)
        {
            subSound.set(static_cast<std::int16_t>(chunk.samples[i] * 32767.0f), i);
        }

        sound.setFrequency(chunk.sample_rate);
        sound += subSound;

        yCDebug(PIPER) << "Synthesized chunk with" << chunk.num_samples << "samples at" << chunk.sample_rate << "Hz";
    }

    return yarp::dev::ReturnValue_ok;
}

// -----------------------------------------------------------------------------
