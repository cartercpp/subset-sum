#include <iostream>
#include <string>
#include <string_view>
#include <stdexcept>
#include <vector>
#include <set>
#include <chrono>
#include <limits>
#include <utility>
#include <algorithm>
#include <numeric>
#include <random>
#include <mutex>
#include <thread>
#include <stop_token>
#include <cstddef>

std::vector<std::string> Split(std::string_view, char) noexcept;

int main()
{
	while (true)
	{
		try
		{
			std::string input;
			int targetSum;

			std::cout << "> ";
			std::getline(std::cin, input);

			if (input.empty())
				break;
			else if ((input[0] != '[') || (input[input.size() - 1] != ']'))
				throw std::runtime_error{ "A data structure must begin with '[' and end with ']'" };

			input.erase(input.begin());
			input.pop_back();

			const std::vector<std::string> splitInput{ Split(input, ' ') };
			std::vector<int> data(splitInput.size(), 0);

			for (std::size_t i = 0; i < splitInput.size(); ++i)
				data[i] = std::stoi(splitInput[i]);

			std::cout << "Sum> ";
			std::cin >> targetSum;
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			std::cout << '\n';

			std::mutex mtx;
			std::set<std::set<std::size_t>> subsets; // stores indices

			auto func = [&](std::stop_token st) {
				std::random_device rd;

				while (!st.stop_requested())
				{
					std::uniform_int_distribution<std::size_t>
						maxSizeDist(1, data.size()),
						indexDist(0, data.size() - 1);

					const std::size_t iterCount = maxSizeDist(rd);
					std::set<std::size_t> indices;

					for (std::size_t iter = 0; iter < iterCount; ++iter)
						indices.emplace(indexDist(rd));

					int sum = 0;
					for (const std::size_t dataIndex : indices)
						sum += data[dataIndex];

					if (sum == targetSum)
					{
						std::unique_lock<std::mutex> lck{ mtx };
						subsets.emplace(std::move(indices));
					}
				}
			};

			// join threads:
			{
				std::stop_source src;
				std::vector<std::jthread> threads(std::thread::hardware_concurrency() - 1);

				for (auto& thr : threads)
					thr = std::jthread{ func, src.get_token() };

				std::this_thread::sleep_for(std::chrono::seconds(1));
				src.request_stop();
			}

			for (const std::set<std::size_t>& indices : subsets)
			{
				std::cout << "[ ";

				for (const std::size_t index : indices)
					std::cout << data[index] << ' ';

				std::cout << "] ";
			}
			std::cout << '\n';
		}
		catch (const std::exception& e)
		{
			std::cout << "Error> " << e.what() << '\n';
		}

		std::cout << std::string(50, '-') << '\n';
	}

	return 0;
}