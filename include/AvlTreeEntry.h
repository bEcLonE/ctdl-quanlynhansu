#ifndef AVL_TREE_ENTRY_H
#define AVL_TREE_ENTRY_H

#include <memory>
#include <string>
#include <string_view>

template<class T>
class AvlTreeEntry {
public:
	/**********************************************************
	 * @Description Tạo nút chỉ mục AVL từ khóa và giá trị.
	 **********************************************************/
	AvlTreeEntry(std::string_view strKey, const T& oValue)
		: _strKey(strKey), _tValue(oValue) {
	}
	std::string _strKey;
	T _tValue;
	int _iHeight = 1;
	std::unique_ptr<AvlTreeEntry> _pLeft;
	std::unique_ptr<AvlTreeEntry> _pRight;
};

#endif
