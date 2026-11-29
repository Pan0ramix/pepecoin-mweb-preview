#pragma once
// Test-only laboratory stop points. The external supervisor sends SIGKILL;
// default execution has no fault injection. Never enabled outside pepereg.
#include <chainparams.h>
#include <chainparamsbase.h>
#include <logging.h>
#include <util/system.h>
#include <csignal>
namespace MWEB {
inline void CrashPoint(const char* point, int height)
{
    if (Params().NetworkIDString() != CBaseChainParams::PEPEREG ||
        gArgs.GetArg("-pepereg-mweb-crashpoint", "") != point ||
        height != gArgs.GetArg("-pepereg-mweb-crashheight", -1)) return;
    LogPrintf("PEPEREG_CRASHPOINT %s height=%d; awaiting external SIGKILL\n", point, height);
    std::raise(SIGSTOP);
}
}
