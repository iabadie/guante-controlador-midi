#ifndef MOTION_DATA_H_
#define MOTION_DATA_H_

struct CCParameters
{
  int sustain = 0;
  int volume = 127;
  int pitchBend = 0;
  int expresion = 0;
};

struct OPParameters
{
  int sendNote = 0;
};

struct MotionDataResult
{
  int note;
  CCParameters ccParameters;
  OPParameters opParameters;
};

#endif
