// https://github.com/50c0019uy/cp-library/blob/main/linear_topk.hpp

#include <algorithm>
#include <array>
#include <cstddef>
#include <functional>
#include <utility>

using namespace std;

template<class T, size_t K, auto comp = less<T>{}, auto proj = identity{}>
requires (K >= 1) && invocable<decltype(proj), T>
         && invocable<
					 decltype(comp),
					 invoke_result_t<decltype(proj), T>,
					 invoke_result_t<decltype(proj), T>>
class linear_topk : public array<T, K> {
	private:
#define v \
	(static_cast<conditional_t<is_const_v<decltype(*this)>, const array<T, K> &, array<T, K> &>>( \
		*this \
	))

	public:
	linear_topk(const T &e) {
		v.fill(e);
	}

	void insert(const T &x) {
		size_t idx = K;

		for(size_t i = 0; i < K; i++) {
			if(invoke(comp, invoke(proj, x), invoke(proj, v[i]))) {
				idx = i;
				break;
			}
		}

		if(idx == K) return;

		for(size_t i = idx; i + 1 < K; i++) {
			v[i + 1] = v[i];
		}

		v[idx] = x;
	}

	void pop(const T &e) {
		for(size_t i = 0; i + 1 < K; i++) {
			v[i] = std::move(v[i + 1]);
		}

		v.back() = e;
	}

	T &top() {
		return v[0];
	}

	const T &top() const {
		return v[0];
	}

	template<size_t K2>
	void merge(const linear_topk<T, K2, comp, proj> &t) {
		for(const T &e : t) {
			insert(e);
		}
	}

	template<size_t K2>
	friend void merge(linear_topk &t, const linear_topk<T, K2, comp, proj> &u) {
		t.merge(u);
	}

#undef v
};

// static_assert(ranges::random_access_range<linear_topk<int, 2>>);
