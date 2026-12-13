#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include "Node.h"
#include <cstddef>
#include <type_traits>
#include <utility>

template<class T>
class LinkedList {
public:
	LinkedList() = default;

	LinkedList(const LinkedList& oOther) {
		LinkedList oListCopy;
		oOther.traverse([&](const T& oValue) {
			oListCopy.insertTail(oValue);
		});
		this->swap(oListCopy);
	}

	LinkedList& operator=(const LinkedList& oOther) {
		if (this != &oOther) {
			LinkedList oListCopy(oOther);
			this->swap(oListCopy);
		}
		return *this;
	}

	~LinkedList() {
		this->clear();
	}

	/**********************************************************
	 * @Description Thêm một phần tử vào đầu danh sách.
	 **********************************************************/
	T& insertHead(const T& oValue) {
		auto* pNode = new Node<T>(oValue);
		pNode->_pNext = this->_pHead;
		this->_pHead = pNode;
		if (!this->_pTail) {
			this->_pTail = pNode;
		}
		++this->_nSize;
		return pNode->_tValue;
	}

	/**********************************************************
	 * @Description Thêm một phần tử vào cuối danh sách.
	 **********************************************************/
	T& insertTail(const T& oValue) {
		auto* pNode = new Node<T>(oValue);
		if (this->_pTail) {
			this->_pTail->_pNext = pNode;
		} else {
			this->_pHead = pNode;
		}
		this->_pTail = pNode;
		++this->_nSize;
		return pNode->_tValue;
	}

	/**********************************************************
	 * @Description Gỡ phần tử đầu nếu danh sách không rỗng.
	 * @return true khi đã gỡ được phần tử.
	 **********************************************************/
	bool removeHead() noexcept {
		if (!this->_pHead) {
			return false;
		}
		this->unlink(nullptr, this->_pHead);
		return true;
	}

	/**********************************************************
	 * @Description Gỡ phần tử đầu tiên thỏa điều kiện.
	 **********************************************************/
	template<class Predicate>
	bool removeByKey(Predicate fnMatches) {
		Node<T>* pPrevious = nullptr;
		for (auto* pNode = this->_pHead; pNode; pNode = pNode->_pNext) {
			if (fnMatches(pNode->_tValue)) {
				this->unlink(pPrevious, pNode);
				return true;
			}
			pPrevious = pNode;
		}
		return false;
	}

	/**********************************************************
	 * @Description Gỡ mọi phần tử thỏa điều kiện.
	 **********************************************************/
	template<class Predicate>
	void removeMatching(Predicate fnMatches) {
		Node<T>* pPrevious = nullptr;
		auto* pNode = this->_pHead;
		while (pNode) {
			auto* pNext = pNode->_pNext;
			if (fnMatches(pNode->_tValue)) {
				this->unlink(pPrevious, pNode);
			} else {
				pPrevious = pNode;
			}
			pNode = pNext;
		}
	}

	/**********************************************************
	 * @Description Tìm phần tử đầu tiên thỏa điều kiện.
	 * @return Con trỏ đến phần tử đầu tiên phù hợp hoặc nullptr.
	 **********************************************************/
	template<class Predicate>
	const T* find(Predicate fnMatches) const {
		for (const auto* pNode = this->_pHead; pNode; pNode = pNode->_pNext) {
			if (fnMatches(pNode->_tValue)) {
				return &pNode->_tValue;
			}
		}
		return nullptr;
	}

	/**********************************************************
	 * @Description Lấy phần tử đầu nếu có.
	 * @return Con trỏ đến phần tử đầu hoặc nullptr khi rỗng.
	 **********************************************************/
	T* getFront() noexcept {
		return this->_pHead ? &this->_pHead->_tValue : nullptr;
	}

	/**********************************************************
	 * @Description Lấy phần tử đầu nếu có.
	 * @return Con trỏ đến phần tử đầu hoặc nullptr khi rỗng.
	 **********************************************************/
	const T* getFront() const noexcept {
		return this->_pHead ? &this->_pHead->_tValue : nullptr;
	}

	/**********************************************************
	 * @Description Duyệt danh sách không sửa dữ liệu.
	 **********************************************************/
	template<class Visitor>
	void traverse(Visitor fnVisit) const {
		for (const auto* pNode = this->_pHead; pNode; pNode = pNode->_pNext) {
			fnVisit(pNode->_tValue);
		}
	}

	/**********************************************************
	 * @Description Duyệt và cho phép sửa dữ liệu.
	 **********************************************************/
	template<class Visitor>
	void traverseMutable(Visitor fnVisit) {
		for (auto* pNode = this->_pHead; pNode; pNode = pNode->_pNext) {
			fnVisit(pNode->_tValue);
		}
	}

	/**********************************************************
	 * @Description Lấy số phần tử.
	 **********************************************************/
	std::size_t getSize() const noexcept {
		return this->_nSize;
	}

	/**********************************************************
	 * @Description Kiểm tra danh sách rỗng.
	 **********************************************************/
	bool isEmpty() const noexcept {
		return !this->_pHead;
	}

	/**********************************************************
	 * @Description Gỡ toàn bộ phần tử.
	 **********************************************************/
	void clear() noexcept {
		while (this->removeHead()) {
		}
	}

	// less must not throw while the links are being rearranged.
	/**********************************************************
	 * @Description Sắp xếp bằng merge sort trên liên kết.
	 * @attention Bộ so sánh phải noexcept để bảo vệ liên kết nút.
	 **********************************************************/
	template<class Less>
	void sort(Less fnLess) {
		static_assert(std::is_nothrow_invocable_r_v<bool, const Less&, const T&, const T&>,
			"LinkedList::sort requires a non-throwing comparator");
		this->_pHead = LinkedList::mergeSort(this->_pHead, fnLess);
		this->_pTail = this->_pHead;
		while (this->_pTail && this->_pTail->_pNext) {
			this->_pTail = this->_pTail->_pNext;
		}
	}

private:
	/**********************************************************
	 * @Description Hoán đổi hai danh sách.
	 **********************************************************/
	void swap(LinkedList& oOther) noexcept {
		std::swap(this->_pHead, oOther._pHead);
		std::swap(this->_pTail, oOther._pTail);
		std::swap(this->_nSize, oOther._nSize);
	}

	/**********************************************************
	 * @Description Tháo và giải phóng một nút.
	 **********************************************************/
	void unlink(Node<T>* pPrevious, Node<T>* pCurrent) noexcept {
		if (pPrevious) {
			pPrevious->_pNext = pCurrent->_pNext;
		} else {
			this->_pHead = pCurrent->_pNext;
		}
		if (pCurrent == this->_pTail) {
			this->_pTail = pPrevious;
		}
		delete pCurrent;
		--this->_nSize;
	}

	/**********************************************************
	 * @Description Sắp xếp các nút bằng phép trộn đệ quy.
	 **********************************************************/
	template<class Less>
	static Node<T>* mergeSort(Node<T>* pHead, const Less& fnLess) {
		if (!pHead || !pHead->_pNext) {
			return pHead;
		}
		auto* pMiddle = pHead;
		for (auto* pFast = pHead->_pNext; pFast && pFast->_pNext; pFast = pFast->_pNext->_pNext) {
			pMiddle = pMiddle->_pNext;
		}
		auto* pRight = pMiddle->_pNext;
		pMiddle->_pNext = nullptr;
		auto* pLeft = LinkedList::mergeSort(pHead, fnLess);
		pRight = LinkedList::mergeSort(pRight, fnLess);
		Node<T>* pResult = nullptr;
		auto** pNext = &pResult;
		while (pLeft && pRight) {
			auto*& pSelected = fnLess(std::as_const(pRight->_tValue), std::as_const(pLeft->_tValue))
			? pRight : pLeft;
			*pNext = pSelected;
			pSelected = pSelected->_pNext;
			pNext = &(*pNext)->_pNext;
		}
		*pNext = pLeft ? pLeft : pRight;
		return pResult;
	}

	Node<T>* _pHead = nullptr;
	Node<T>* _pTail = nullptr;
	std::size_t _nSize = 0;
};

#endif
