        extern  _port_getc, _port_getc_timeout
        extern  _port_getbuf_slip_dual
        extern  _port_putc, _port_putbuf_slip

        extern  getbuf_done

        extern  timeout_init, timeout_check, timeout_cleanup

        ; The IO window's copy at the top of page 1, over this ROM's last
        ; four bytes, so a call needs no slot changes.
        IO_OFFSET       EQU     (0x4000 + 0x3FFC)
        IO_GETC         EQU     (IO_OFFSET + 0)
        IO_STATUS       EQU     (IO_OFFSET + 1)
        IO_PUTC         EQU     (IO_OFFSET + 2)
        IO_CONTROL      EQU     (IO_OFFSET + 3)

        SLIP_END        EQU     0xC0
        SLIP_ESC        EQU     0xDB
        SLIP_ESC_END    EQU     0xDC
        SLIP_ESC_ESC    EQU     0xDD
