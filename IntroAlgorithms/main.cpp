#include <iostream>
#include <vector>
#include <array>
#include <climits>
#include <type_traits>
#include <memory>


namespace algorithm {
	template <typename Iterator, typename Compare>
	void insertSort(Iterator begin, Iterator end, Compare comp) {
		if (begin == end) return;

		for (auto j = begin + 1; j != end; j++) {
			auto key = *j;
			auto i = j;
			while (i != begin && comp(key, *(i - 1))) *(i--) = *(i - 1);
			*i = key;
		}
	}
	template <typename Iterator>
	void insertSort(Iterator begin, Iterator end) {
		insertSort(begin, end, std::less<typename std::iterator_traits<Iterator>::value_type>());
	}


	template <typename Iterator, typename Compare>
	void selectSort(Iterator begin, Iterator end, Compare comp) {
		if (begin == end) return;

		for (auto i = begin; i != end - 1; i++) {
			auto key = i;
			for (auto j = i + 1; j != end; j++) {
				if (*key > *j) key = j;
			}
			if (comp(*key, *i)) {
				auto temp = *i;
				*i = *key;
				*key = temp;
			}
		}
	}

	template <typename Iterator>
	void selectSort(Iterator begin, Iterator end) {
		selectSort(begin, end, std::less<typename std::iterator_traits<Iterator>::value_type>());
	}

	template <typename Iterator, typename Compare>
	void merge(Iterator begin, Iterator mid, Iterator end, Compare comp) {

		using ValueType = typename std::iterator_traits<Iterator>::value_type;

		std::vector<ValueType> L(begin, mid);
		std::vector<ValueType> R(mid, end);

		auto i = L.begin();
		auto j = R.begin();

		auto k = begin;


		while (i != L.end() && j != R.end()) {
			if (comp(*i, *j)) {
				*k = *i;
				i++;
			}
			else {
				*k = *j;
				++j;
			}
			++k;
		}

		if (i != L.end()) {
			std::copy(i, L.end(), k);
		}
		if (j != R.end()) {
			std::copy(j, R.end(), k);
		}
	}

	template <typename Iterator, typename Compare>
	void mergeSort(Iterator begin, Iterator end, Compare comp) {
		auto distance = std::distance(begin, end);
		if (distance > 1) {
			auto mid = begin + (distance / 2);
			mergeSort(begin, mid, comp);
			mergeSort(mid, end, comp);
			merge(begin, mid, end, comp);
		}
	}

	template <typename Iterator>
	void mergeSort(Iterator begin, Iterator end) {
		mergeSort(begin, end, std::less<typename std::iterator_traits<Iterator>::value_type>());
	}

}

namespace exercise {
	// 2.1-2
	void binary_add_arr(std::vector<int>& A, std::vector<int>& B, std::vector<int>& C) {
		if (A.size() != B.size()) return;
		if (C.size() != A.size() + 1) return;
		int i{}, carry = 0;
		for (i = A.size() - 1; i >= 0; i--) {
			int sum = A[i] + B[i] + carry;
			C[static_cast<std::vector<int, std::allocator<int>>::size_type>(i) + 1] = sum % 2;
			carry = sum >> 1;
		}
		C[0] = carry;
	}
}


int main() {
	std::vector<int> A = { { 1, 30, 15, 12, 23, 89, 1, 23} };
	for (const auto& a : A) std::cout << a << " "; std::cout << "\n";
	algorithm::mergeSort(A.begin(), A.end());
	for (const auto& a : A) std::cout << a << " "; std::cout << "\n";

	//auto mid = A.begin()  A.end();
	auto distance = std::distance(A.begin(), A.end());
	auto mid = A.begin() + (distance / 2);

	std::cout << *mid << std::endl;
}