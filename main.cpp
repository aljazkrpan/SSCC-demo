#include <algorithm>
#include <array>
#include <cstddef>
#include <iostream>
#include <string_view>
#include <vector>

constexpr std::array<char, 8> COMPANY_PREFIX{3, 4, 2, 6, 0, 3, 1, 1};

std::string_view barcode(std::string_view input) {
    std::vector<char> digits;

    for (char ch : input) {
        if (ch < '0' || ch > '9') {
            return "The bar code must consist only of digits.";
        }
        digits.push_back(static_cast<char>(ch - '0'));
    }

    if (digits.size() != 20) {
        return "The bar code must be exactly 20 digits long.";
    }

    if (digits[0] != 0 || digits[1] != 0) {
        return "The bar code must start with 00";
    }

    if (!std::equal(COMPANY_PREFIX.begin(), COMPANY_PREFIX.end(), digits.begin() + 3)) {
        return "From the 4th to 11th digit, bar code must contain company prefix 34260311";
    }

    int sum = 0;
    for (std::size_t i = 2; i < 19; ++i) {
        const int weight = i % 2 == 0 ? 3 : 1;
        sum += digits[i] * weight;
    }
    const int checkDigit = (10 - sum % 10) % 10;
    if (digits[19] != checkDigit) {
        return "The check sum failed.";
    }

    return {};
}

int runUnitTests() {
    struct TestCase {
        std::string_view input;
        bool expectedValid;
    };

    constexpr std::array<TestCase, 14> tests{{
        {"00034260311130776594", true},
        {"02044260311130776512", false},
        {"00034260311130776144", false},
        {"00034260311130776570", true},
        {"0003426031113077646", false},
        {"00034260321130774636", false},
        {"00134260311123456783", true},
        {"00134260311123456790", true},
        {"00134260311123456784", false},
        {"00144260311123456782", false},
        {"01134260311123456783", false},
        {"0013426031112345678", false},
        {"001342603111234567830", false},
        {"00134260311123456A83", false},
    }};

    bool allPassed = true;
    for (const auto& test : tests) {
        const auto error = barcode(test.input);
        const bool valid = error.empty();
        if (valid != test.expectedValid) {
            std::cerr << "Test failed for " << test.input << ". Expected "
                      << (test.expectedValid ? "valid" : "invalid") << ". "
                      << (valid ? "Barcode was accepted." : error) << '\n';
            allPassed = false;
        } else if (!valid) {
            std::cout << test.input << " rejected as expected. " << error << '\n';
        } else {
            std::cout << test.input << " accepted as expected.\n";
        }
    }

    if (!allPassed) {
        return 1;
    }

    std::cout << "All " << tests.size() << " barcode tests passed.\n";
    return 0;
}

int main(int argc, char* argv[]) {
    if (argc > 2) {
        std::cerr << "Expected at most one barcode argument.\n";
        return 1;
    }

    if (argc <= 1) {
        return runUnitTests();
    }

    const auto error = barcode(argv[1]);
    if (!error.empty()) {
        std::cerr << error << '\n';
        return 1;
    }

    std::cout << "The bar code is VALID." << std::endl;
    return 0;
}
