#ifndef RAMMAPPER_H
#define RAMMAPPER_H

// Include after board_defs.h, which supplies BusSignals and the pin numbers.

#include <cstdint>

#ifdef RD_PIN
#include <hardware/structs/sio.h>

// The 128K memory mapper in subslot 3: 8 segments of 16K, one per page, picked
// by the mapper ports FCh-FFh. The storage is the upper half of the user ROM
// pool (UserROM::ramHalf). Port reads are never answered: a machine with an
// internal mapper drives the readback, and a second driver would be a bus
// conflict.
class RamMapper
{
public:
  static constexpr unsigned SEGMENTS = 8;
  static constexpr unsigned SEGMENT_SIZE = 16384;

private:
  uint8_t *_ram = nullptr;
  uint8_t _segment[4] = { 3, 2, 1, 0 };   // the BIOS's power-on values

  inline uint32_t offset(uint16_t addr) const {
    return (_segment[addr >> 14] & (SEGMENTS - 1)) * SEGMENT_SIZE + (addr & (SEGMENT_SIZE - 1));
  }

public:
  inline void attach(uint8_t *ram) { _ram = ram; return; }

  // Core 1: an OUT to FCh-FFh, captured by io_write. Tracked even while the RAM
  // is off, since the ports are shared with any internal mapper.
  inline void writePort(BusSignals io) { _segment[io.addr & 3] = io.data; return; }

  inline uint8_t read(uint16_t addr) const { return _ram[offset(addr)]; }

  // Core 1: send_bus captures a cycle before /WR falls, and a cycle without /RD
  // may be a refresh rather than a write. Confirms the write on the live pins
  // and takes the data when /WR is low.
  inline void write(BusSignals bus) {
    for (;;) {
      uint32_t pins = sio_hw->gpio_in;
      if ((pins & 0xFFFF) != bus.addr)
        return;                               // the cycle is over
      if (!(pins & (1u << WR_PIN))) {
        _ram[offset(bus.addr)] = (uint8_t) (pins >> D0_PIN);
        return;
      }
      // /SLTSL is inverted by the GPIO override: 1 while asserted.
      if (!(sio_hw->gpio_hi_in & (1u << (SLTSL_PIN - 32))))
        return;                               // /SLTSL ended with no /WR: a refresh
    }
  }
};

#else // ! RD_PIN

class RamMapper
{
public:
  inline void attach(uint8_t *) {}
  template <typename T> inline void writePort(T) {}
  inline uint8_t read(uint16_t) const { return 0xFF; }
  template <typename T> inline void write(T) {}
};

#endif // RD_PIN

#endif // RAMMAPPER_H
