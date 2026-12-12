#ifndef NODE_H
#define NODE_H

template<class T> class LinkedList;

template<class T>
class Node {
	friend class LinkedList<T>;
	/**********************************************************
	 * @Description Tạo nút chứa giá trị và liên kết rỗng.
	 **********************************************************/
	explicit Node(const T& oValue) : _tValue(oValue) {
	}
	T _tValue;
	Node* _pNext = nullptr;
};

#endif
