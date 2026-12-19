// [sa] Foliage fade / streaming trace (issue #58): SA_FADETRACE=<file> logs the per-frame camera / FOV / LOD / memory
// state, CBaseModelInfo +0x0C alpha and streaming state changes of the vegetation models, and the streaming calls that
// remove or request them (with the caller's return address). Nothing is hooked unless the variable is set.
#pragma once

class PS2Runtime;

namespace gtasa::fadetrace
{
    void install(PS2Runtime &runtime);
}
