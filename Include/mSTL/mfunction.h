#pragma once



namespace mf {
	template <typename T>
	T& max(const T& ele1, const T& ele2) {
		return (ele1 > ele2) ? ele1 : ele2;
	}
	template <typename T>
	T& min(const T& ele1, const T& ele2) {
		return (ele1 > ele2) ? ele1 : ele2;
	}

	template <typename T>
	class less {
		less() = default;
		~less() = default;

		bool operator ()(const T& ele1, const T& ele2) {
			return ele2 < ele1;
		}
	};
	template <typename T>
	class greater {
		greater() = default;
		~greater() = default;

		bool operator ()(const T& ele1, const T& ele2) {
			return ele2 > ele1;
		}
	};

	template <typename T>
	class Hash {

		unsigned long long operator(const T& elem_) {
			return 10;
		}
	};
}