#pragma once

// =========================================================================
// ВАРИАНТ 53: Генератор последовательностей простых чисел с оптимизацией
// =========================================================================

#include <string>
#include <vector>
#include <cmath>
#include "../../json.hpp" // Путь к файлу json.hpp

namespace TaskVariant {

    struct Input {
        int range_start;
        int range_end;
        std::string algorithm;
    };

    struct Output {
        int count;
        long long sum;
        std::vector<int> primes;
        std::string algorithm_used;
    };

    inline bool parse(const nlohmann::json& j, Input& in) {
        if (!j.contains("range_start") || !j.contains("range_end")) return false;
        in.range_start = j["range_start"].get<int>();
        in.range_end = j["range_end"].get<int>();
        in.algorithm = j.value("algorithm", "auto");
        return true;
    }

    inline std::string validate(const Input& in) {
        if (in.range_start < 2) return "range_start must be >= 2";
        if (in.range_end < in.range_start) return "range_end must be >= range_start";
        if (in.range_end > 1000000) return "range_end is too large (max 1,000,000)";
        return "";
    }

    inline Output calculate(const Input& in) {
        Output out;
        int n = in.range_end;
        out.algorithm_used = "sieve_of_eratosthenes";

        std::vector<bool> is_prime(n + 1, true);
        if (n >= 0) is_prime[0] = false;
        if (n >= 1) is_prime[1] = false;

        for (int p = 2; p * p <= n; p++) {
            if (is_prime[p]) {
                for (int i = p * p; i <= n; i += p)
                    is_prime[i] = false;
            }
        }

        out.count = 0;
        out.sum = 0;
        for (int p = in.range_start; p <= n; p++) {
            if (is_prime[p]) {
                out.primes.push_back(p);
                out.count++;
                out.sum += p;
            }
        }
        return out;
    }

    inline nlohmann::json to_json(const Output& out) {
        nlohmann::json res;
        res["count"] = out.count;
        res["sum"] = out.sum;
        res["primes"] = out.primes;
        res["algorithm_used"] = out.algorithm_used;
        return res;
    }
}