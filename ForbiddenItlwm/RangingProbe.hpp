//
//  RangingProbe.hpp
//  Probe hook for Apple Watch Auto Unlock ranging requests (issue #85).
//
//  The probe is off by default. It is enabled either by the boot argument
//  -itlawdlrangingprobe or by ITLRangingProbeEnabled in the IOKit personality
//  (tools/build.py --probe). All state lives in AirportItlwmV2.cpp so every
//  translation unit shares one set of counters.
//
//  When enabled, the ranging virtuals acknowledge ENABLE/START/AUTHENTICATE
//  and may emit synthetic ranging notifications with benign fields so a
//  tester can observe whether macOS proceeds. Request fields are copied
//  byte-wise.
//

#ifndef RangingProbe_hpp
#define RangingProbe_hpp

#include <IOKit/IOService.h>

namespace RangingProbe {

enum Site {
    kCmdEnable = 0,        // APPLE80211_IOC_RANGING_ENABLE  (241)
    kCmdStart,             // APPLE80211_IOC_RANGING_START   (242)
    kCmdAuthenticate,      // APPLE80211_IOC_RANGING_AUTHENTICATE (243)
    kCmdCaps,              // APPLE80211_IOC_RANGING_CAPS    (266)
    kGetEnable,
    kGetStart,
    kGetCaps,
    kSetEnable,
    kSetStart,
    kSetAuthenticate,
    kDispatchIoctl,
    kDispatchSkywalk1,
    kDispatchSkywalk2,
    kEmitAuth,             // synthetic authentication notification posted
    kEmitResult,           // synthetic measurement notification posted
    kCoexProtection,       // awdl0 P2P_COEX_PROTECTION acked
    kSiteCount
};

// Called once from AirportItlwm::init. Reads the boot args/personality and
// publishes the initial snapshot when enabled.
void init(IOService *owner);

bool enabled();
uint32_t capsMask();

// Counts one virtual entry point. Safe to call from any translation unit.
void note(Site site);

// Counts a dispatch-site call and, when the command is a known ranging
// selector, the matching command counter. cmd/request are integers supplied
// by the caller; data is not touched.
void noteRequest(Site site, unsigned cmd, unsigned request);

// Probe responses for the three SET virtuals. They return kIOReturnSuccess
// (and emit synthetic notifications where useful) only when the probe is
// enabled; otherwise they are exact no-ops returning kIOReturnUnsupported.
// Payloads are copied byte-wise, never dereferenced as a typed struct.
IOReturn handleEnable(IOService *controller, const void *data);
IOReturn handleStart(IOService *controller, const void *data);
IOReturn handleAuthenticate(IOService *controller, const void *data);

} // namespace RangingProbe

#endif /* RangingProbe_hpp */
