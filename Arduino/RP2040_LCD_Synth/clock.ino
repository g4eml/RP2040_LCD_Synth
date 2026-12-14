// Local timing clock.
//
// The beacon schedule runs on a repeating 120 second cycle: 0-59 is the even minute, 60-119 is the odd minute.
//
// The clock's position in the cycle comes from the RP2040's free-running 64-bit microsecond hardware timer,
// which is clocked from the crystal. It does not count loop passes. Setting the clock only stores an offset
// against that timer, so the clock keeps correct time whatever the rest of the code is doing: slow screen
// redraws, the Config screen, the USB serial menu, or any other blocking code.
//
// The clock is set by:
//   clockSet()        - set to a given position in the cycle (used by GPS synchronisation)
//   clockStartCycle() - the "Sync Time" button. The cycle starts (second 0 of an even minute) one second later.

#define CLOCK_CYCLE_MS 120000L

int64_t clockOffsetMs = 0;              //cycle position = (hardware timer in ms + clockOffsetMs) modulo CLOCK_CYCLE_MS

//hardware timer in milliseconds. 64-bit, so it does not wrap.
int64_t clockNowMs(void)
{
  return (int64_t)(time_us_64() / 1000ULL);
}

//current position in the 120 second cycle, in milliseconds (0 - 119999)
int32_t clockCycleMs(void)
{
  int64_t t = (clockNowMs() + clockOffsetMs) % CLOCK_CYCLE_MS;
  if(t < 0) t += CLOCK_CYCLE_MS;
  return (int32_t) t;
}

//current second in the 120 second cycle (0 - 119)
int clockSeconds(void)
{
  return clockCycleMs() / 1000;
}

//set the clock so that it is now cycleMs milliseconds into the 120 second cycle
void clockSet(int32_t cycleMs)
{
  clockOffsetMs = (int64_t) cycleMs - clockNowMs();
}

//manual sync. The cycle starts (second 0 of an even minute) one second from now.
void clockStartCycle(void)
{
  clockSet(CLOCK_CYCLE_MS - 1000);
}

//difference between the local clock and a reference cycle position in milliseconds, wrapped to +/- 60 seconds.
//Positive means the local clock is ahead.
int32_t clockErrorMs(int32_t referenceMs)
{
  int32_t err = (clockCycleMs() - referenceMs) % CLOCK_CYCLE_MS;
  if(err >= CLOCK_CYCLE_MS / 2) err -= CLOCK_CYCLE_MS;
  if(err < -CLOCK_CYCLE_MS / 2) err += CLOCK_CYCLE_MS;
  return err;
}
