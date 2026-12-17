#ifdef _WIN32
extern "C" char *strcasestr(const char *, const char *);
#endif
#include "wave_light.h"
static_assert(!std::is_abstract_v<esphome::wave_light::WaveLight>);
