#include "../serverSide/server.hpp"
#include "../clientSide/client.hpp"

int	parcPassword( std::string serverPass ) {
	if (serverPass.empty()) {
		std::cout << "Password error: empty input." << std::endl;
		return -1;
	}

	int lenPass = serverPass.length();
	if (lenPass < 4 || lenPass > 10) {
		std::cout << "Password error: Not the requested length. [4-10]" << std::endl;
		return -1;
	}

	char c = '@';
	char a = '#';
	bool haveSp = false;
	for (size_t i = 0; i < serverPass.length(); i++)
	{
		if (!std::isprint(serverPass[i]) && !std::isdigit(serverPass[i]) && !std::isalpha(serverPass[i])) {
			std::cout << "Password error: Not valid password respict the rules." << std::endl;
			return -1;
		}
		if (c == serverPass[i] || a == serverPass[i]) {
			haveSp = true;
		}
	}
	if (haveSp == false) {
		std::cout << "Password error: Password should have a special character[@, #]." << std::endl;
		return -1;
	}

	return 1;
}
