#include <string>
#include <string_view>
#include <vector>
#include <ranges>
#include <algorithm>

std::vector<std::string> Split(std::string_view data, char splitChar) noexcept
{
	auto splitData = data | std::views::split(splitChar);

	std::vector<std::string> output;
	output.reserve(
		std::ranges::distance(std::ranges::begin(splitData), std::ranges::end(splitData))
	);

	for (auto&& substr : splitData)
		output.emplace_back(std::ranges::begin(substr), std::ranges::end(substr));

	return output;
}