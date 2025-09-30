add_library(btstack STATIC)

# TODO clean this up from unused files

target_sources(btstack
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/ad_parser.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/btstack_audio.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/btstack_base64_decoder.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/btstack_hid_parser.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/btstack_crypto.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/btstack_linked_list.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/btstack_memory.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/btstack_memory_pool.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/btstack_ring_buffer.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/btstack_run_loop.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/btstack_slip.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/btstack_tlv.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/btstack_util.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/hci.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/hci_cmd.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/hci_dump.c
#        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/hci_transport_em9304_spi.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/hci_transport_h4.c
#        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/hci_transport_h5.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/l2cap.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/l2cap_signaling.c

        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/classic/a2dp_sink.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/classic/a2dp_source.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/classic/avdtp.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/classic/avdtp_acceptor.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/classic/avdtp_initiator.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/classic/avdtp_sink.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/classic/avdtp_source.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/classic/avdtp_util.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/classic/avrcp.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/classic/avrcp_browsing_controller.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/classic/avrcp_browsing_target.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/classic/avrcp_controller.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/classic/avrcp_cover_art_client.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/classic/avrcp_media_item_iterator.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/classic/avrcp_target.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/classic/bnep.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/classic/btstack_cvsd_plc.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/classic/btstack_link_key_db_memory.c
#        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/classic/btstack_link_key_db_static.c
#        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/classic/btstack_link_key_db_tlv.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/classic/btstack_sbc_decoder_bluedroid.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/classic/btstack_sbc_encoder_bluedroid.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/classic/btstack_sbc_plc.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/classic/device_id_server.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/classic/goep_client.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/classic/hfp.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/classic/hfp_ag.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/classic/hfp_gsm_model.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/classic/hfp_hf.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/classic/hfp_msbc.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/classic/hfp_codec.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/classic/hid_device.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/classic/hsp_ag.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/classic/hsp_hs.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/classic/obex_iterator.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/classic/pan.c
#        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/classic/pbap_client.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/classic/rfcomm.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/classic/sdp_client.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/classic/sdp_client_rfcomm.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/classic/sdp_server.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/classic/sdp_util.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/classic/spp_server.c

        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/platform/embedded/btstack_run_loop_embedded.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/platform/embedded/btstack_uart_block_embedded.c

        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/platform/embedded/hci_dump_embedded_stdout.c

        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/example/gap_inquiry.c

        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/chipset/cc256x/btstack_chipset_cc256x.c

)

target_include_directories(btstack
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/src/classic

        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/chipset/cc256x

        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/platform/embedded

        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/3rd-party/yxml
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/3rd-party/bluedroid/decoder/include
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/3rd-party/bluedroid/encoder/include
)
