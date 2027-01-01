#include <charconv>
#include <climits>
#include <cstddef>
#include <stdexcept>
#include <string>
#include <system_error>
#include "converter.h"

using namespace std;

string_view trim(string_view text) {
	size_t first = text.find_first_not_of(WHITESPACE);
	return first == string_view::npos ? string_view() : text.substr(first, text.find_last_not_of(WHITESPACE) - first + 1);
}

void checkRange(long long value, int min, int max) {
	if (value < min || value > max) {
		throw invalid_argument("value out of range (" + to_string(min) + " to " + to_string(max) + ")");
	}
}

int parseInRange(string_view text, int min, int max) {
	size_t digits = !text.empty() && (text[0] == '-' || text[0] == '+') ? 1 : 0;
	if (digits == text.size() || text.find_first_not_of("0123456789", digits) != string_view::npos) {
		throw invalid_argument("invalid number '" + string(text) + "'");
	}

	long long value = 0;
	const char* begin = text.data() + (text[0] == '+' ? 1 : 0); // from_chars rejects a leading '+'
	if (from_chars(begin, text.data() + text.size(), value).ec == errc::result_out_of_range) value = LLONG_MAX;
	checkRange(value, min, max);
	return static_cast<int>(value);
}

array<char, 32> toBinary(uint32_t word) {
	array<char, 32> binary{};
	for (size_t i = 0; i < binary.size(); i++) binary[i] = (word >> (31 - i)) & 1u ? '1' : '0';
	return binary;
}

array<char, 8> toHex(uint32_t word) {
	array<char, 8> hexadecimal{};
	for (size_t i = 0; i < hexadecimal.size(); i++) hexadecimal[i] = "0123456789abcdef"[(word >> (28 - 4 * i)) & 0xFu];
	return hexadecimal;
}
