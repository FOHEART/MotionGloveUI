/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */

/**
 * @file  DevicePropertiesDialog.h
 * @brief 设备属性对话框：展示指定 SN 左右手的在线状态、连接方式与串口名。
 * @ingroup mg_libh2ui
 *
 * @details
 * 外壳继承 CarbonUIDialog（深色无边框圆角面板 + 标题条 + 仅关闭按钮），标题用 setTitleText()。
 * 正文左右两列水平排布（左手在左、右手在右，中间 2px 垂直分隔线），每列内部垂直排列
 * "在线状态 / 连接方式 / COM 端口" 三行；不使用任何滚动条，窗体 adjustSize() 自适应内容。
 * 数据每 1 秒用 QTimer 轮询 SDK 缓存刷新（在线标志由串口线程写、UI 线程无锁读，允许一帧旧值）。
 *
 * 多语言约定：本子模块不依赖主程序的 `common/LanguageManager.h`。语言切换通过
 * `QCoreApplication::instance()` 下 `inherits("LanguageManager")` 的对象以字符串信号槽
 * （`SIGNAL(languageChanged(QString))`）连接；当前语言代码由构造函数传入或经 signal 更新。
 *
 * 线程安全：仅 GUI 线程使用。
 */

#ifndef DEVICE_PROPERTIES_DIALOG_H
#define DEVICE_PROPERTIES_DIALOG_H

#include "CarbonUIDialog.h"
#include "libh2ui_global.h"

#include <QtCore/QString>
#include <QtCore/QTimer>

class QLabel;

/**
 * @brief 设备属性对话框：按 SN 展示左右手在线状态、连接方式与 COM 端口。
 *
 * 非模态（调用方以 show() 弹出并持有指针，WA_DeleteOnClose 自动回收）。
 * 打开期间 QTimer 每秒刷新一次内容；关闭即停止刷新。
 */
class LIBH2UI_API DevicePropertiesDialog : public CarbonUIDialog
{
  Q_OBJECT

public:
  /**
   * @brief 构造设备属性对话框并初始化 UI。
   * @param[in] sn       要展示的手套序列号（设备树卡片的 serialNumber）
   * @param[in] langCode 当前语言代码（"zh" / "en"）；用于文案中英选择，默认 "zh"
   * @param[in] parent   父控件，可为 nullptr
   */
  explicit DevicePropertiesDialog(unsigned int sn,
                                  QString langCode = QStringLiteral("zh"),
                                  QWidget* parent = nullptr);
  ~DevicePropertiesDialog() override = default;

private slots:
  /** @brief 语言切换槽（字符串信号槽连接用）：保存新语言码并重译 UI。 */
  void onLanguageChanged(const QString& langCode);

private:
  /** @brief 从 SDK 读取最新状态并刷新左右两列文本。 */
  void refreshStatus();
  /** @brief 语言切换后重译标题、固定标签与状态文案。 */
  void retranslateUI();
  /** @brief 以代码创建左右两列、分隔线与各信息标签，并 adjustSize()。 */
  void setupUI();

  unsigned int m_sn = 0;                                    ///< 当前展示的手套序列号
  QString m_language = QStringLiteral("zh");                ///< 当前语言代码（"zh" / "en"）
  QTimer* m_refreshTimer = nullptr;                         ///< 1 秒状态刷新定时器

  QLabel* m_snValueLabel = nullptr;                         ///< 序列号数值标签

  QLabel* m_leftTitleLabel = nullptr;                       ///< "左手" 列标题
  QLabel* m_leftOnlineLabel = nullptr;                      ///< 左手在线状态标签
  QLabel* m_leftOnlineValue = nullptr;                      ///< 左手在线状态值
  QLabel* m_leftConnLabel = nullptr;                        ///< 左手连接方式标签
  QLabel* m_leftConnValue = nullptr;                        ///< 左手连接方式值
  QLabel* m_leftComLabel = nullptr;                         ///< 左手 COM 端口标签
  QLabel* m_leftComValue = nullptr;                         ///< 左手 COM 端口值

  QLabel* m_rightTitleLabel = nullptr;                      ///< "右手" 列标题
  QLabel* m_rightOnlineLabel = nullptr;                     ///< 右手在线状态标签
  QLabel* m_rightOnlineValue = nullptr;                     ///< 右手在线状态值
  QLabel* m_rightConnLabel = nullptr;                       ///< 右手连接方式标签
  QLabel* m_rightConnValue = nullptr;                       ///< 右手连接方式值
  QLabel* m_rightComLabel = nullptr;                        ///< 右手 COM 端口标签
  QLabel* m_rightComValue = nullptr;                        ///< 右手 COM 端口值
};

#endif // DEVICE_PROPERTIES_DIALOG_H
