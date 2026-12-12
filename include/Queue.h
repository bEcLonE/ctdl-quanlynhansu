#ifndef QUEUE_H
#define QUEUE_H

#include "LinkedList.h"

template<class T>
class Queue {
public:
	/**********************************************************
	 * @Description Thêm phần tử vào cuối hàng đợi.
	 **********************************************************/
	void enqueue(const T& oValue) {
		this->_oItems.insertTail(oValue);
	}

	/**********************************************************
	 * @Description Gỡ phần tử đầu hàng đợi.
	 * @return true nếu đã gỡ phần tử; false nếu hàng đợi rỗng.
	 **********************************************************/
	bool dequeue() noexcept {
		return this->_oItems.removeHead();
	}

	/**********************************************************
	 * @Description Xem phần tử đầu.
	 * @return Con trỏ đến phần tử đầu hoặc nullptr nếu rỗng.
	 **********************************************************/
	const T* getFront() const noexcept {
		return this->_oItems.getFront();
	}

	/**********************************************************
	 * @Description Kiểm tra hàng đợi rỗng.
	 * @return true nếu hàng đợi rỗng; false nếu không.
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

	/**********************************************************
	 * @Description Gỡ các phần tử thỏa điều kiện.
	 **********************************************************/
	template<class Predicate>
	void removeMatching(Predicate fnMatches) {
		this->_oItems.removeMatching(fnMatches);
	}

private:
	LinkedList<T> _oItems;
};

#endif
