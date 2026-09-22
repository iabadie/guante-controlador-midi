#ifndef PORTS_HPP
#define PORTS_HPP

// Ports

#define I1_PORT 36 // I1
#define I2_PORT 34 // I2
#define I3_PORT 35 // I3
#define I4_PORT 32 // I4

// The flex/volume sensor is wired on the same physical pin as I2_PORT.
// NOTE: I2_PORT is also used today by the second finger touch sensor
// (see main.cpp). Both can't be read at the same time on real hardware -
// this only works because the volume path (setup mode) isn't reachable yet.
#define FLEX_PORT I2_PORT

#endif // PORTS_HPP
