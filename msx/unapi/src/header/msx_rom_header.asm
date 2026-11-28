        EXTERN rom_init
        EXTERN call_handler
        EXTERN device_handler
        EXTERN UNAPI_ENTRY

_header_start:
        defb "AB"               ; MSX ROM Signature
        defw rom_init           ; INIT: the UNAPI's, then FujiNet BASIC's
        defw call_handler       ; STATEMENT: CALL commands
        defw device_handler     ; DEVICE: "N:"
        defw 0                  ; TEXT: none

        ;;  Pad to 16 bytes from the start of the header
        defs 16 - ($ - _header_start), 0

        ;; At 4010h: lets a client that ran before our INIT find and call it.
        defb "FUJINET",0

        ;; At 4018h: the UNAPI entry point, for a client that cannot ask
        ;; EXTBIO for it because our INIT has not run yet.
        jp UNAPI_ENTRY
