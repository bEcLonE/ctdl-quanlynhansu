#ifndef AVL_TREE_H
#define AVL_TREE_H

#include "AvlTreeEntry.h"
#include <memory>
#include <string_view>
#include <utility>

template<class T>
class AvlTree {
	using Entry = AvlTreeEntry<T>;
	using Link = std::unique_ptr<Entry>;

public:
	/**********************************************************
	 * @Description Thêm khóa và giá trị vào cây AVL.
	 * @return true nếu đã chèn;
	 *         false nếu khóa bị trùng.
	 **********************************************************/
	bool insert(std::string_view strKey, const T& oValue) {
		return AvlTree::insert(this->_pRoot, strKey, oValue);
	}

	/**********************************************************
	 * @Description Tìm giá trị theo khóa.
	 * @return Con trỏ đến giá trị nếu có;
	 *         nullptr nếu khóa không tồn tại.
	 **********************************************************/
	const T* search(std::string_view strKey) const noexcept {
		auto* pEntry = this->_pRoot.get();
		while (pEntry && strKey != pEntry->_strKey) {
			pEntry = strKey < pEntry->_strKey ? pEntry->_pLeft.get() : pEntry->_pRight.get();
		}
		return pEntry ? &pEntry->_tValue : nullptr;
	}

	/**********************************************************
	 * @Description Xóa khóa khỏi cây AVL.
	 * @return true nếu xóa được khóa;
	 *         false nếu không có khóa.
	 **********************************************************/
	bool remove(std::string_view strKey) noexcept {
		return AvlTree::remove(this->_pRoot, strKey);
	}

	/**********************************************************
	 * @Description Duyệt cây theo thứ tự giữa.
	 **********************************************************/
	template<class Visitor>
	void traverseInOrder(Visitor fnVisit) const {
		AvlTree::traverse(this->_pRoot.get(), fnVisit, Order::IN);
	}

	/**********************************************************
	 * @Description Duyệt cây theo thứ tự trước.
	 **********************************************************/
	template<class Visitor>
	void traversePreOrder(Visitor fnVisit) const {
		AvlTree::traverse(this->_pRoot.get(), fnVisit, Order::PRE);
	}

	/**********************************************************
	 * @Description Duyệt cây theo thứ tự sau.
	 **********************************************************/
	template<class Visitor>
	void traversePostOrder(Visitor fnVisit) const {
		AvlTree::traverse(this->_pRoot.get(), fnVisit, Order::POST);
	}

	/**********************************************************
	 * @Description Xóa toàn bộ cây.
	 **********************************************************/
	void clear() noexcept {
		this->_pRoot.reset();
	}

private:
	enum class Order {
		IN,
		PRE,
		POST
	};

	/**********************************************************
	 * @Description Lấy chiều cao nút.
	 * @return Chiều cao của nút hoặc 0 nếu nút rỗng.
	 **********************************************************/
	static int getHeight(const Link& pEntry) noexcept {
		return pEntry ? pEntry->_iHeight : 0;
	}

	/**********************************************************
	 * @Description Cập nhật chiều cao nút.
	 **********************************************************/
	static void refresh(Entry& oEntry) noexcept {
		const int iLeft = AvlTree::getHeight(oEntry._pLeft);
		const int iRight = AvlTree::getHeight(oEntry._pRight);
		oEntry._iHeight = 1 + (iLeft > iRight ? iLeft : iRight);
	}

	/**********************************************************
	 * @Description Tính độ lệch chiều cao.
	 * @return Hiệu chiều cao cây con trái và cây con phải.
	 **********************************************************/
	static int getBalance(const Link& pEntry) noexcept {
		return AvlTree::getHeight(pEntry->_pLeft) - AvlTree::getHeight(pEntry->_pRight);
	}

	/**********************************************************
	 * @Description Quay trái cây con.
	 **********************************************************/
	static void rotateLeft(Link& oRoot) noexcept {
		auto pPivot = std::move(oRoot->_pRight);
		oRoot->_pRight = std::move(pPivot->_pLeft);
		AvlTree::refresh(*oRoot);
		pPivot->_pLeft = std::move(oRoot);
		AvlTree::refresh(*pPivot);
		oRoot = std::move(pPivot);
	}

	/**********************************************************
	 * @Description Quay phải cây con.
	 **********************************************************/
	static void rotateRight(Link& oRoot) noexcept {
		auto pPivot = std::move(oRoot->_pLeft);
		oRoot->_pLeft = std::move(pPivot->_pRight);
		AvlTree::refresh(*oRoot);
		pPivot->_pRight = std::move(oRoot);
		AvlTree::refresh(*pPivot);
		oRoot = std::move(pPivot);
	}

	/**********************************************************
	 * @Description Cân bằng cây con sau thay đổi.
	 **********************************************************/
	static void rebalance(Link& oRoot) noexcept {
		if (!oRoot) {
			return;
		}
		AvlTree::refresh(*oRoot);
		// Cây lệch trái: xoay kép trái-phải nếu cây con trái lệch phải.
		if (AvlTree::getBalance(oRoot) > 1) {
			if (AvlTree::getBalance(oRoot->_pLeft) < 0) {
				AvlTree::rotateLeft(oRoot->_pLeft);
			}
			AvlTree::rotateRight(oRoot);
		} else if (AvlTree::getBalance(oRoot) < -1) {
			// Cây lệch phải: xoay kép phải-trái nếu cây con phải lệch trái.
			if (AvlTree::getBalance(oRoot->_pRight) > 0) {
				AvlTree::rotateRight(oRoot->_pRight);
			}
			AvlTree::rotateLeft(oRoot);
		}
	}

	/**********************************************************
	 * @Description Thêm khóa và giá trị vào cây AVL.
	 * @return true nếu đã chèn;
	 *         false nếu khóa bị trùng.
	 **********************************************************/
	static bool insert(Link& oRoot, std::string_view strKey, const T& oValue) {
		if (!oRoot) {
			oRoot = std::make_unique<Entry>(strKey, oValue);
			return true;
		}
		if (strKey == oRoot->_strKey) {
			return false;
		}
		const bool bInserted = AvlTree::insert(strKey < oRoot->_strKey ? oRoot->_pLeft : oRoot->_pRight, strKey, oValue);
		AvlTree::rebalance(oRoot);
		return bInserted;
	}

	/**********************************************************
	 * @Description Tách nút nhỏ nhất.
	 * @return Con trỏ sở hữu nút nhỏ nhất vừa được tách.
	 **********************************************************/
	static Link detachMin(Link& oRoot) noexcept {
		if (!oRoot->_pLeft) {
			auto pMinimum = std::move(oRoot);
			oRoot = std::move(pMinimum->_pRight);
			return pMinimum;
		}
		auto pMinimum = AvlTree::detachMin(oRoot->_pLeft);
		AvlTree::rebalance(oRoot);
		return pMinimum;
	}

	/**********************************************************
	 * @Description Xóa khóa khỏi cây AVL.
	 * @return true nếu xóa được khóa;
	 *         false nếu không có khóa.
	 **********************************************************/
	static bool remove(Link& oRoot, std::string_view strKey) noexcept {
		if (!oRoot) {
			return false;
		}
		if (strKey != oRoot->_strKey) {
			const bool bRemoved = AvlTree::remove(strKey < oRoot->_strKey ? oRoot->_pLeft : oRoot->_pRight, strKey);
			AvlTree::rebalance(oRoot);
			return bRemoved;
		}
		auto pOld = std::move(oRoot);
		if (!pOld->_pRight) {
			oRoot = std::move(pOld->_pLeft);
		} else {
			oRoot = AvlTree::detachMin(pOld->_pRight);
			oRoot->_pLeft = std::move(pOld->_pLeft);
			oRoot->_pRight = std::move(pOld->_pRight);
		}
		AvlTree::rebalance(oRoot);
		return true;
	}

	/**********************************************************
	 * @Description Duyệt cây theo thứ tự yêu cầu.
	 **********************************************************/
	template<class Visitor>
	static void traverse(const Entry* pEntry, Visitor& fnVisit, const Order eOrder) {
		if (!pEntry) {
			return;
		}
		switch (eOrder) {
			case Order::PRE:
				fnVisit(pEntry->_strKey, pEntry->_tValue);
				AvlTree::traverse(pEntry->_pLeft.get(), fnVisit, eOrder);
				AvlTree::traverse(pEntry->_pRight.get(), fnVisit, eOrder);
				break;
			case Order::IN:
				AvlTree::traverse(pEntry->_pLeft.get(), fnVisit, eOrder);
				fnVisit(pEntry->_strKey, pEntry->_tValue);
				AvlTree::traverse(pEntry->_pRight.get(), fnVisit, eOrder);
				break;
			case Order::POST:
				AvlTree::traverse(pEntry->_pLeft.get(), fnVisit, eOrder);
				AvlTree::traverse(pEntry->_pRight.get(), fnVisit, eOrder);
				fnVisit(pEntry->_strKey, pEntry->_tValue);
				break;
			default:
				break;
		}
	}

	Link _pRoot;
};

#endif
