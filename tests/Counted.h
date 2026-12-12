#ifndef COUNTED_H
#define COUNTED_H

class Counted {
public:
	/**********************************************************
	 * @Description Tạo đối tượng được theo dõi trong kiểm thử.
	 **********************************************************/
	Counted();
	/**********************************************************
	 * @Description Sao chép và mô phỏng lỗi cấp phát khi cần.
	 **********************************************************/
	Counted(const Counted& oOther);
	/**********************************************************
	 * @Description Giảm số đối tượng đang tồn tại.
	 **********************************************************/
	~Counted();
	static int _iLive;
	static int _iCopiesBeforeFailure;
};

#endif
