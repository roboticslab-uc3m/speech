# FIXME: workaround to overcome upstream breaking changes.
set(ALLOW_DEVICE_PARAM_PARSER_GENERATION ON CACHE BOOL "Allow YARP to (re)build device param parsers")

add_subdirectory(eSpeakSynthesizer)
add_subdirectory(LlamaGPT)
add_subdirectory(PiperSynthesizer)
add_subdirectory(VoskTranscription)
