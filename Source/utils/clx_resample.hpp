/**
 * @file clx_resample.hpp
 *
 * Changes the number of frames of a CLX animation.
 */
#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

namespace devilution {

enum class ClxResampleMode : uint8_t {
	/** Spreads the source frames evenly, for animations that repeat. */
	Loop,
	/** Keeps the first and last source frames, for animations that play once. */
	Once,
};

/** @brief Returns which source frame to show as frame `frame` out of `numFrames`. */
[[nodiscard]] size_t ResampledFrameIndex(size_t frame, size_t numFrames, size_t numSourceFrames, ClxResampleMode mode);

/**
 * @brief Appends a copy of a CLX sprite list or sheet that has `numFrames` frames per list.
 *
 * Frames are repeated or dropped as needed.
 *
 * @param data A CLX sprite list, or a sprite sheet if `numLists` is not 0.
 * @param numLists Number of lists in the sheet, or 0 for a single list.
 * @param numFrames Number of frames per list in the output.
 * @param mode How to pick the frames.
 * @param out The output is appended here.
 */
void AppendResampledClx(const uint8_t *data, uint16_t numLists, size_t numFrames, ClxResampleMode mode, std::vector<uint8_t> &out);

} // namespace devilution
