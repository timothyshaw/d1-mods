#include <cstddef>
#include <cstdint>
#include <vector>

#include <gtest/gtest.h>

#include "engine/clx_sprite.hpp"
#include "utils/clx_resample.hpp"

namespace devilution {
namespace {

/** A list of frames that are 1 pixel wide and high. Each frame's only data byte is its number. */
std::vector<uint8_t> MakeList(uint8_t numFrames, uint8_t firstValue = 0)
{
	constexpr size_t FrameSize = 7; // 6 bytes of header and 1 byte of data.
	const size_t headerSize = 4 * (numFrames + 2U);
	std::vector<uint8_t> data(headerSize + numFrames * FrameSize);
	data[0] = numFrames;
	for (size_t i = 0; i <= numFrames; ++i)
		data[4 * (i + 1)] = static_cast<uint8_t>(headerSize + i * FrameSize);
	for (size_t i = 0; i < numFrames; ++i) {
		uint8_t *frame = &data[headerSize + i * FrameSize];
		frame[0] = 6;
		frame[2] = 1;
		frame[4] = 1;
		frame[6] = static_cast<uint8_t>(firstValue + i);
	}
	return data;
}

std::vector<uint8_t> FrameValues(ClxSpriteList list)
{
	std::vector<uint8_t> values;
	for (const ClxSprite sprite : list) {
		EXPECT_EQ(sprite.pixelDataSize(), 1U);
		values.push_back(sprite.pixelData()[0]);
	}
	return values;
}

TEST(ClxResampleTest, RepeatsFramesOfALoop)
{
	const std::vector<uint8_t> input = MakeList(3);
	std::vector<uint8_t> output;
	AppendResampledClx(input.data(), 0, 6, ClxResampleMode::Loop, output);
	EXPECT_EQ(FrameValues(ClxSpriteList { output.data() }), (std::vector<uint8_t> { 0, 0, 1, 1, 2, 2 }));
	EXPECT_EQ(ClxSpriteList { output.data() }.dataSize(), output.size());
}

TEST(ClxResampleTest, DropsFramesButKeepsTheEndsOfASingleShot)
{
	const std::vector<uint8_t> input = MakeList(16);
	std::vector<uint8_t> output;
	AppendResampledClx(input.data(), 0, 4, ClxResampleMode::Once, output);
	EXPECT_EQ(FrameValues(ClxSpriteList { output.data() }), (std::vector<uint8_t> { 0, 5, 10, 15 }));
}

TEST(ClxResampleTest, ResamplesEveryListOfASheet)
{
	const std::vector<uint8_t> first = MakeList(2, 10);
	const std::vector<uint8_t> second = MakeList(2, 20);
	std::vector<uint8_t> input(8);
	input[0] = 8;
	input[4] = static_cast<uint8_t>(8 + first.size());
	input.insert(input.end(), first.begin(), first.end());
	input.insert(input.end(), second.begin(), second.end());

	std::vector<uint8_t> output;
	AppendResampledClx(input.data(), 2, 3, ClxResampleMode::Once, output);
	const ClxSpriteSheet sheet { output.data(), 2 };
	EXPECT_EQ(FrameValues(sheet[0]), (std::vector<uint8_t> { 10, 11, 11 }));
	EXPECT_EQ(FrameValues(sheet[1]), (std::vector<uint8_t> { 20, 21, 21 }));
	EXPECT_EQ(sheet.dataSize(), output.size());
}

} // namespace
} // namespace devilution
