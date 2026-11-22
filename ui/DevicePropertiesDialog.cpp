/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */

/**
 * @file  DevicePropertiesDialog.cpp
 * @brief DevicePropertiesDialog 的实现：UI 装配、定时刷新与语言切换。
 * @ingroup mg_libh2ui
 */

#include "../include/DevicePropertiesDialog.h"

#include "CarbonUIDialog.h"
#include "h2sdk.h"

#include <QtCore/QCoreApplication>
#include <QtCore/QString>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QVBoxLayout>

#include <array>
#include <utility>

namespace {

/** @brief 把在线布尔量按当前语言翻译成中文 / 英文文案。 */
QString onlineText(bool online, bool chinese)
{
  if (chinese) {
    return online ? QStringLiteral("在线") : QStringLiteral("离线");
  }
  return online ? QStringLiteral("Online") : QStringLiteral("Offline");
}

/** @brief 把 SDK 连接类型枚举按当前语言翻译成中文 / 英文文案。 */
QString connectionText(H2_SDK_ConnectionType type, bool chinese)
{
  switch (type) {
    case H2_SDK_CONN_WIRED:
      return chinese ? QStringLiteral("有线连接") : QStringLiteral("Wired");
    case H2_SDK_CONN_WIRELESS:
      return chinese ? QStringLiteral("无线连接") : QStringLiteral("Wireless");
    case H2_SDK_CONN_UNKNOWN:
    default:
      return chinese ? QStringLiteral("未连接") : QStringLiteral("Not connected");
  }
}

/** @brief 构造一行 "标签: 数值" 的横向布局；返回数值标签供后续刷新。 */
QLabel* makeInfoRow(QVBoxLayout* column, const QString& labelText, QLabel*& labelOut)
{
  auto* row = new QHBoxLayout();
  row->setContentsMargins(0, 0, 0, 0);
  row->setSpacing(8);

  labelOut = new QLabel(labelText);
  labelOut->setObjectName(QStringLiteral("devicePropKey"));
  labelOut->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
  labelOut->setStyleSheet(QStringLiteral("color: #ffffff;"));

  auto* value = new QLabel(QStringLiteral("-"));
  value->setObjectName(QStringLiteral("devicePropValue"));
  value->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
  value->setStyleSheet(QStringLiteral("color: #ffffff;"));

  row->addWidget(labelOut, 0, Qt::AlignLeft);
  row->addWidget(value, 1, Qt::AlignRight);
  column->addLayout(row);
  return value;
}

}  // namespace

DevicePropertiesDialog::DevicePropertiesDialog(unsigned int sn,
                                               QString langCode,
                                               QWidget* parent)
  : CarbonUIDialog(tr("设备属性 / Device Properties"), parent)
  , m_sn(sn)
  , m_language(std::move(langCode))
  , m_refreshTimer(new QTimer(this))
{
  setModal(false);
  setAttribute(Qt::WA_DeleteOnClose, true);

  setupUI();
  refreshStatus();

  m_refreshTimer->setInterval(1000);
  connect(m_refreshTimer, &QTimer::timeout, this, &DevicePropertiesDialog::refreshStatus);
  m_refreshTimer->start();

  // 子模块不依赖主程序 LanguageManager 头文件：从 QCoreApplication 子对象里按类名找到单例，
  // 用字符串信号槽订阅语言变更（与 h2SettingsDialog / h2CsvRecord 等既有做法一致）。
  QObject* app = QCoreApplication::instance();
  if (app != nullptr) {
    for (QObject* obj : app->children()) {
      if (obj != nullptr && obj->inherits("LanguageManager")) {
        connect(obj, SIGNAL(languageChanged(QString)),
                this, SLOT(onLanguageChanged(QString)));
        break;
      }
    }
  }
}

void DevicePropertiesDialog::setupUI()
{
  auto* body = findChild<QWidget*>(QStringLiteral("CarbonUIDialogBody"));
  auto* bodyLayout = qobject_cast<QVBoxLayout*>(body != nullptr ? body->layout() : nullptr);
  if (bodyLayout == nullptr) {
    return;
  }

  bodyLayout->setContentsMargins(20, 16, 20, 20);
  bodyLayout->setSpacing(12);

  // 序列号行
  auto* snRow = new QHBoxLayout();
  snRow->setContentsMargins(0, 0, 0, 0);
  snRow->setSpacing(8);
  auto* snKey = new QLabel(tr("序列号 / Serial Number"));
  snKey->setObjectName(QStringLiteral("devicePropKey"));
  snKey->setStyleSheet(QStringLiteral("color: #ffffff;"));
  m_snValueLabel = new QLabel(QString::number(m_sn, 16).toUpper());
  m_snValueLabel->setObjectName(QStringLiteral("devicePropValue"));
  m_snValueLabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
  m_snValueLabel->setStyleSheet(QStringLiteral("color: #ffffff;"));
  snRow->addWidget(snKey, 0, Qt::AlignLeft);
  snRow->addWidget(m_snValueLabel, 1, Qt::AlignRight);
  bodyLayout->addLayout(snRow);

  // 左右两列容器
  auto* columns = new QHBoxLayout();
  columns->setContentsMargins(0, 0, 0, 0);
  columns->setSpacing(16);

  auto* leftColumn = new QVBoxLayout();
  leftColumn->setContentsMargins(0, 0, 0, 0);
  leftColumn->setSpacing(8);
  auto* rightColumn = new QVBoxLayout();
  rightColumn->setContentsMargins(0, 0, 0, 0);
  rightColumn->setSpacing(8);

  m_leftTitleLabel = new QLabel(tr("左手 / Left Hand"));
  m_leftTitleLabel->setObjectName(QStringLiteral("devicePropHandTitle"));
  m_rightTitleLabel = new QLabel(tr("右手 / Right Hand"));
  m_rightTitleLabel->setObjectName(QStringLiteral("devicePropHandTitle"));
  m_leftTitleLabel->setStyleSheet(QStringLiteral("color: #ffffff; font-weight: bold;"));
  m_rightTitleLabel->setStyleSheet(QStringLiteral("color: #ffffff; font-weight: bold;"));
  leftColumn->addWidget(m_leftTitleLabel);
  rightColumn->addWidget(m_rightTitleLabel);

  m_leftOnlineValue = makeInfoRow(leftColumn, tr("在线状态 / Status"), m_leftOnlineLabel);
  m_leftConnValue = makeInfoRow(leftColumn, tr("连接方式 / Connection"), m_leftConnLabel);
  m_leftComValue = makeInfoRow(leftColumn, tr("COM 端口 / COM Port"), m_leftComLabel);

  m_rightOnlineValue = makeInfoRow(rightColumn, tr("在线状态 / Status"), m_rightOnlineLabel);
  m_rightConnValue = makeInfoRow(rightColumn, tr("连接方式 / Connection"), m_rightConnLabel);
  m_rightComValue = makeInfoRow(rightColumn, tr("COM 端口 / COM Port"), m_rightComLabel);

  columns->addLayout(leftColumn, 1);
  // 2px 垂直分隔线：显式给该控件自身设样式表（父级 stylesheet 会干扰 palette 方案）
  auto* divider = new QWidget(body);
  divider->setObjectName(QStringLiteral("devicePropDivider"));
  divider->setFixedWidth(2);
  divider->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
  divider->setStyleSheet(QStringLiteral("background-color: #6f6f6f;"));
  columns->addWidget(divider);
  columns->addLayout(rightColumn, 1);

  bodyLayout->addLayout(columns, 1);

  adjustSize();
}

void DevicePropertiesDialog::refreshStatus()
{
  unsigned int leftOnline = 0;
  unsigned int rightOnline = 0;
  H2_SDK_getStatus(m_sn, Side_Left, &leftOnline, nullptr, nullptr);
  H2_SDK_getStatus(m_sn, Side_Right, &rightOnline, nullptr, nullptr);

  H2_SDK_ConnectionType leftConn = H2_SDK_CONN_UNKNOWN;
  H2_SDK_ConnectionType rightConn = H2_SDK_CONN_UNKNOWN;
  std::array<char, 32> leftPort = {{0}};
  std::array<char, 32> rightPort = {{0}};
  const auto portBufSize = static_cast<unsigned int>(leftPort.size());
  H2_SDK_getConnectionInfo(m_sn, Side_Left, &leftConn, leftPort.data(), portBufSize);
  H2_SDK_getConnectionInfo(m_sn, Side_Right, &rightConn, rightPort.data(), portBufSize);

  const bool chinese = m_language == QLatin1String("zh");

  m_leftOnlineValue->setText(onlineText(leftOnline != 0, chinese));
  m_rightOnlineValue->setText(onlineText(rightOnline != 0, chinese));

  m_leftConnValue->setText(connectionText(leftConn, chinese));
  m_rightConnValue->setText(connectionText(rightConn, chinese));

  // 无线时 dongle 串口名对左右手相同；为免歧义，仅有线时显示 COM 端口。
  m_leftComValue->setText(leftConn == H2_SDK_CONN_WIRED
      ? QString::fromLatin1(leftPort.data()) : QStringLiteral("-"));
  m_rightComValue->setText(rightConn == H2_SDK_CONN_WIRED
      ? QString::fromLatin1(rightPort.data()) : QStringLiteral("-"));
}

void DevicePropertiesDialog::onLanguageChanged(const QString& langCode)
{
  m_language = langCode;
  retranslateUI();
}

void DevicePropertiesDialog::retranslateUI()
{
  setTitleText(tr("设备属性 / Device Properties"));
  if (m_snValueLabel != nullptr) {
    m_snValueLabel->setText(QString::number(m_sn, 16).toUpper());
  }
  if (m_leftTitleLabel != nullptr) {
    m_leftTitleLabel->setText(tr("左手 / Left Hand"));
  }
  if (m_rightTitleLabel != nullptr) {
    m_rightTitleLabel->setText(tr("右手 / Right Hand"));
  }
  if (m_leftOnlineLabel != nullptr) {
    m_leftOnlineLabel->setText(tr("在线状态 / Status"));
  }
  if (m_rightOnlineLabel != nullptr) {
    m_rightOnlineLabel->setText(tr("在线状态 / Status"));
  }
  if (m_leftConnLabel != nullptr) {
    m_leftConnLabel->setText(tr("连接方式 / Connection"));
  }
  if (m_rightConnLabel != nullptr) {
    m_rightConnLabel->setText(tr("连接方式 / Connection"));
  }
  if (m_leftComLabel != nullptr) {
    m_leftComLabel->setText(tr("COM 端口 / COM Port"));
  }
  if (m_rightComLabel != nullptr) {
    m_rightComLabel->setText(tr("COM 端口 / COM Port"));
  }
  refreshStatus();
}
