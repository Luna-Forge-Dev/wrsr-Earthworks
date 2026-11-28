#pragma once
#include "../core/state_store.h"
#include "tesmio_api.h"

namespace ew {
enum class StateSaveResult { Saved, SkippedExitSnapshot, Failed };
enum class StateLoadResult { Loaded, Missing, Corrupt, TerrainMismatch, Unavailable };
struct MismatchedCompanion {
    std::string path;
    std::vector<uint8_t> bytes;
};
StateSaveResult SaveDurableState(const TsmHost* host, void* world, const DurableState& state);
StateLoadResult LoadDurableState(const TsmHost* host, void* world, DurableState* state, MismatchedCompanion* mismatch);
bool DiscardMismatchedCompanion(const MismatchedCompanion& mismatch);
} // namespace ew
