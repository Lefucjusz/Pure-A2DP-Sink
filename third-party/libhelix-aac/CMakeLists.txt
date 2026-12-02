add_library(libhelix-aac STATIC)

target_sources(libhelix-aac
    PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/libhelix-aac/aacdec.c
        ${CMAKE_CURRENT_LIST_DIR}/libhelix-aac/aactabs.c
        ${CMAKE_CURRENT_LIST_DIR}/libhelix-aac/bitstream.c
        ${CMAKE_CURRENT_LIST_DIR}/libhelix-aac/buffers.c
        ${CMAKE_CURRENT_LIST_DIR}/libhelix-aac/dct4.c
        ${CMAKE_CURRENT_LIST_DIR}/libhelix-aac/decelmnt.c
        ${CMAKE_CURRENT_LIST_DIR}/libhelix-aac/dequant.c
        ${CMAKE_CURRENT_LIST_DIR}/libhelix-aac/fft.c
        ${CMAKE_CURRENT_LIST_DIR}/libhelix-aac/filefmt.c
        ${CMAKE_CURRENT_LIST_DIR}/libhelix-aac/huffmanaac.c
        ${CMAKE_CURRENT_LIST_DIR}/libhelix-aac/hufftabs.c
        ${CMAKE_CURRENT_LIST_DIR}/libhelix-aac/imdct.c
        ${CMAKE_CURRENT_LIST_DIR}/libhelix-aac/noiseless.c
        ${CMAKE_CURRENT_LIST_DIR}/libhelix-aac/pns.c
#        ${CMAKE_CURRENT_LIST_DIR}/libhelix-aac/sbr.c
#        ${CMAKE_CURRENT_LIST_DIR}/libhelix-aac/sbrfft.c
#        ${CMAKE_CURRENT_LIST_DIR}/libhelix-aac/sbrfreq.c
#        ${CMAKE_CURRENT_LIST_DIR}/libhelix-aac/sbrhfadj.c
#        ${CMAKE_CURRENT_LIST_DIR}/libhelix-aac/sbrhfgen.c
#        ${CMAKE_CURRENT_LIST_DIR}/libhelix-aac/sbrhuff.c
#        ${CMAKE_CURRENT_LIST_DIR}/libhelix-aac/sbrimdct.c
#        ${CMAKE_CURRENT_LIST_DIR}/libhelix-aac/sbrmath.c
#        ${CMAKE_CURRENT_LIST_DIR}/libhelix-aac/sbrqmf.c
#        ${CMAKE_CURRENT_LIST_DIR}/libhelix-aac/sbrside.c
#        ${CMAKE_CURRENT_LIST_DIR}/libhelix-aac/sbrtabs.c
        ${CMAKE_CURRENT_LIST_DIR}/libhelix-aac/stproc.c
        ${CMAKE_CURRENT_LIST_DIR}/libhelix-aac/tns.c
        ${CMAKE_CURRENT_LIST_DIR}/libhelix-aac/trigtabs.c
)

target_include_directories(libhelix-aac
    PUBLIC
        ${CMAKE_CURRENT_LIST_DIR}/libhelix-aac
)

target_compile_definitions(libhelix-aac
    PRIVATE
        USE_DEFAULT_STDLIB
)
