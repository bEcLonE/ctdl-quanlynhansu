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
	 * @return true nếu đã gỡ phần tử; false nếu ngăn xếp rỗng.
	 **********************************************************/
	bool pop() noexcept {
		return this->_oItems.removeHead();
	}

	/**********************************************************
	 * @Description Xem phần tử đỉnh.
	 * @return Con trỏ đến phần tử đỉnh hoặc nullptr nếu rỗng.
	 **********************************************************/
	const T* peek() const noexcept {
		return this->_oItems.getFront();
	}

	/**********************************************************
	 * @Description Kiểm tra ngăn xếp rỗng.
	 * @return true nếu ngăn xếp rỗng; false nếu không.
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
