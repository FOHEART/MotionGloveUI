/**
 * @file  h2SkeletonWidget.h
 * @brief 手部骨骼显示控件的声明。
 * @ingroup h2ui
 * @version 1.0.0
 *
 * @details
 * 含 Q_OBJECT，需 moc 生成元对象代码；依赖 uic 生成的 ui_*.h。
 * 函数级参数与返回值说明见各函数自身的注释块。
 */

#pragma once

#include <QWidget>
#include "ui_h2SkeletonWidget.h"

/**
 * @brief 手部骨骼层级树面板。
 *
 * @details 用 QTreeWidget 展示 SDK 给出的骨骼结构，方便排查父子关系；
 *          界面由 uic 生成的 `ui_h2SkeletonWidget.h` 提供。
 */
class h2SkeletonWidget : public QWidget
{
	Q_OBJECT

public:
	/**
	 * @brief 构造控件、建立骨骼树并应用样式表。
	 * @param[in] parent 父控件，**可为 nullptr**。
	 */
	h2SkeletonWidget(QWidget *parent = nullptr);

	/** @brief 析构。界面对象按值持有，自动析构。 */
	~h2SkeletonWidget();

	/**
	 * @brief 外部（3D 场景）选中骨骼时高亮树中对应项。
	 *
	 * @param[in] skeletonIndex KHSL42 骨骼索引；越界或 −1 时清除当前高亮。
	 *
	 * @details 用 QSignalBlocker 屏蔽选择变更信号，避免「3D→树→3D」的信号回环；
	 *          同时滚动列表让被选中项可见。
	 */
	void highlightSkeletonItem(int skeletonIndex);

signals:
	/**
	 * @brief 用户在树里点选了某段骨骼。
	 *
	 * @param[in] skeletonIndex KHSL42 骨骼索引，取值 [0, KHSL42_Count)；含 10 个指尖末端。
	 *
	 * @note 只由用户点击触发；外部调用 highlightSkeletonItem() 不会发本信号。
	 */
	void skeletonSelectionChanged(int skeletonIndex);

private:
	/** @brief uic 生成的界面对象（按值持有）。 */
	Ui::h2SkeletonWidgetClass ui;
	/**
	 * @brief 按 SDK 提供的骨骼层级填充树控件。
	 * @post 重复调用会先清空再重建，不会累积重复节点。
	 */
	void populateSkeletonTree();
	/** @brief 应用深色主题样式表（背景、字色、选中色）。 */
	void applyStylesheet();
};

