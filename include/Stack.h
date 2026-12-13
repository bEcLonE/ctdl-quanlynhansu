#ifndef STACK_H
#define STACK_H

#include "LinkedList.h"

template<class T>
class Stack {
public:
	/**********************************************************
	 * @Description Đưa phần tử lên đỉnh.
	 **********************************************************/
	void push(const T& oValue) {
		this->_oItems.insertHead(oValue);
	}

	/**********************************************************
	 * @Description Gỡ phần tử đỉnh.
	 **********************************************************/
	bool pop() noexcept {
		return this->_oItems.removeHead();
	}

	/**********************************************************
	 * @Description Xem phần tử đỉnh.
	 **********************************************************/
	const T* peek() const noexcept {
		return this->_oItems.getFront();
	}

	/**********************************************************
	 * @Description Kiểm tra ngăn xếp rỗng.
	 **********************************************************/
	bool isEmpty() const noexcept {
		return this->_oItems.isEmpty();
	}

	/**********************************************************
	 * @Description Gỡ toàn bộ phần tử.
	 **********************************************************/
	void clear() noexcept {
		this->_oItems.clear();
	}

private:
	LinkedList<T> _oItems;
};

#endif
