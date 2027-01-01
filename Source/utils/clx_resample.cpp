#include "utils/clx_resample.hpp"

#include "engine/clx_sprite.hpp"
#include "utils/endian_write.hpp"

namespace devilution {

namespace {

void AppendResampledList(ClxSpriteList list, size_t numFrames, ClxResampleMode mode, std::vector<uint8_t> &out)
{
	const size_t listStart = out.size();
	const size_t headerSize = 4 * (numFrames + 2);
	out.resize(listStart + headerSize);
	WriteLE32(&out[listStart], static_cast<uint32_t>(numFrames));

	for (size_t i = 0; i < numFrames; ++i) {
		const size_t source = ResampledFrameIndex(i, numFrames, list.numSprites(), mode);
		WriteLE32(&out[listStart + 4 * (i + 1)], static_cast<uint32_t>(out.size() - listStart));
		out.insert(out.end(), list.data() + list.spriteOffset(source), list.data() + list.spriteOffset(source + 1));
	}
	WriteLE32(&out[listStart + 4 * (numFrames + 1)], static_cast<uint32_t>(out.size() - listStart));
}

} // namespace

size_t ResampledFrameIndex(size_t frame, size_t numFrames, size_t numSourceFrames, ClxResampleMode mode)
{
	if (mode == ClxResampleMode::Loop)
		return frame * numSourceFrames / numFrames;
	if (numFrames <= 1)
		return 0;
	return (frame * (numSourceFrames - 1) + (numFrames - 1) / 2) / (numFrames - 1);
}

void AppendResampledClx(const uint8_t *data, uint16_t numLists, size_t numFrames, ClxResampleMode mode, std::vector<uint8_t> &out)
{
	if (numLists == 0) {
		AppendResampledList(ClxSpriteList { data }, numFrames, mode, out);
		return;
	}

	const ClxSpriteSheet sheet { data, numLists };
	const size_t sheetStart = out.size();
	out.resize(sheetStart + 4 * static_cast<size_t>(numLists));
	for (size_t i = 0; i < numLists; ++i) {
		WriteLE32(&out[sheetStart + 4 * i], static_cast<uint32_t>(out.size() - sheetStart));
		AppendResampledList(sheet[i], numFrames, mode, out);
	}
}

} // namespace devilution
