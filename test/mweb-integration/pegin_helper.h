#pragma once
#include <mw/models/crypto/Hash.h>
#include <script/script.h>

// Test-only helper; function body identical to L.
inline CScript GetScriptForPegin(const mw::Hash& kernel_id)
{
    CScript script;
    script << CScript::EncodeOP_N(MWEB_PEGIN_WITNESS_VERSION);
    script << kernel_id.vec();
    return script;
}
