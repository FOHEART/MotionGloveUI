/**
 * @file  h2FingerAdjustEnhancedWidget.cpp
 * @brief 手指角度调节（增强模式）面板控件的实现。
 * @ingroup h2ui
 * @version 1.0.0
 *
 * @details
 * 多语言切换由 LanguageManager 的 languageChanged 信号驱动；控件样式统一由 CarbonUIClass 提供；通过 MotionGloveLLSDK 读写设备配置；界面布局由同名 .ui 文件生成。
 * 函数级说明见对应头文件，此处不再重复 @param / @return。
 */

#pragma execution_character_set("utf-8")

#include "h2FingerAdjustEnhancedWidget.h"
#include "CarbonUIClass.h"
#include "CarbonUIQPushButton.h"
#include "groupboxcollapser.h"
#include <QLocale>

#ifdef _WIN32
#include <windows.h>
#else

#endif

#include "motionGloveSDK.h"
#include <QtCore/QMetaObject>
#include <QtCore/QCoreApplication>

h2FingerAdjustEnhancedWidget::h2FingerAdjustEnhancedWidget(QWidget *parent)
	: QWidget(parent)
{
	ui.setupUi(this);
	CarbonUIClass::setWidgetLabelsStyleRecursively(this);
	// install event filter to block wheel events on the stretch slider
	ui.HS_figureAngleStretch->installEventFilter(this);
	ui.HS_thumbFigureAngleX->installEventFilter(this);
	ui.HS_thumbFigureAngleY->installEventFilter(this);
	ui.HS_thumbFigureAngleZ->installEventFilter(this);

	CarbonUIQPushButton::applyStyle(ui.PB_rotResetLockYaw, CarbonUIQPushButton::Shape_RoundAll);
	CarbonUIQPushButton::applyStyle(ui.PB_rotResetLockYaw_undo, CarbonUIQPushButton::Shape_RoundAll);


	ui.GBX_fingerAngleLockYaw->setEnabled(false);

	{
		// 撤销按钮只显示圆圈式撤销符号（↺ U+21BA），不再显示文字；用途由 tooltip 说明。
		// 固定 30×30 正方形，配合 Shape_RoundAll 的 10px 圆角呈圆角正方形。
		QFont undoFont = ui.PB_rotResetLockYaw_undo->font();
		undoFont.setPointSize(12);
		ui.PB_rotResetLockYaw_undo->setFont(undoFont);
		ui.PB_rotResetLockYaw_undo->setFixedSize(QSize(30, 30));
		ui.PB_rotResetLockYaw_undo->setText(QString(1, QChar(0x21BA)));
		ui.PB_rotResetLockYaw_undo->setToolTip(QObject::tr("撤销重置"));
	}
	//隐藏拇指x z的设置
	ui.HS_thumbFigureAngleX->hide();
	ui.LBL_thumbFigureAngleX->hide();
	//ui.HS_thumbFigureAngleY->hide();
	//ui.LBL_thumbFigureAngleY->hide();

	QObject::connect(ui.HS_figureAngleStretch, SIGNAL(valueChanged(int)), this, SLOT(onSliderFigureAngleStretchChanged(int)));
	QObject::connect(ui.HS_figureAngleStretch, SIGNAL(sliderReleased()), this, SLOT(onSliderFigureAngleStretchReleased()));


	//---start 拇指的角度
	QObject::connect(ui.HS_thumbFigureAngleX, SIGNAL(valueChanged(int)), this, SLOT(onSliderThumbFigureAngleZChanged(int)));
	QObject::connect(ui.HS_thumbFigureAngleX, SIGNAL(sliderReleased()), this, SLOT(onSliderThumbFigureAngleZReleased()));

	QObject::connect(ui.HS_thumbFigureAngleY, SIGNAL(valueChanged(int)), this, SLOT(onSliderThumbFigureAngleZChanged(int)));
	QObject::connect(ui.HS_thumbFigureAngleY, SIGNAL(sliderReleased()), this, SLOT(onSliderThumbFigureAngleZReleased()));

	QObject::connect(ui.HS_thumbFigureAngleZ, SIGNAL(valueChanged(int)), this, SLOT(onSliderThumbFigureAngleZChanged(int)));
	QObject::connect(ui.HS_thumbFigureAngleZ, SIGNAL(sliderReleased()), this, SLOT(onSliderThumbFigureAngleZReleased()));

	setupLanguageChangeConnection();
	retranslateUI();
}

h2FingerAdjustEnhancedWidget::~h2FingerAdjustEnhancedWidget()
{
}

void h2FingerAdjustEnhancedWidget::ensureCollapserInstalled()
{
	if (m_collapserInstalled)
	{
		return;
	}

	QGroupBoxCollapser::installIntoGroupBox(ui.GBX_fingerAngleLockYaw, 0, true);
	m_collapserInstalled = true;
}

void h2FingerAdjustEnhancedWidget::setIsLeftHand(bool val)
{
	m_bIsLeftHand = val;
	m_bIsRightHand = !val;
	retranslateUI();
	ensureCollapserInstalled();
}

void h2FingerAdjustEnhancedWidget::setIsRightHand(bool val)
{
	m_bIsRightHand = val;
	m_bIsLeftHand = !val;
	retranslateUI();
	ensureCollapserInstalled();
}

void h2FingerAdjustEnhancedWidget::setIsEnable(bool val)
{
	m_bIsEnable = val;

	ui.GBX_fingerAngleLockYaw->setEnabled(val);
}

void h2FingerAdjustEnhancedWidget::readGloveConfigFileToUI(void)
{
	MotionGloveConfigMgr newX2Suit;
	unsigned int sn = m_gloveSN;
	bool isFind = CoreSdk_getCurrentX2SuitBySn(sn, newX2Suit);
	if (isFind)
	{
		if (m_bIsLeftHand)
		{
			/*指尖活动量*/
			ui.HS_figureAngleStretch->setValue(newX2Suit.LeftFingerEnhancedModeFistAngle);
			//ui.HS_figureAngleStretch_R->setValue(newX2Suit.RightFingerAngleStretch);
				/*拇指*/
			ui.HS_thumbFigureAngleY->setValue(newX2Suit.angleAdditionEuler[KHS32_LeftHandThumb1][1]);
			ui.HS_thumbFigureAngleZ->setValue(newX2Suit.angleAdditionEuler[KHS32_LeftHandThumb1][2]);
		}
		else if (m_bIsRightHand)
		{
			/*指尖活动量*/
			ui.HS_figureAngleStretch->setValue(newX2Suit.RightFingerEnhancedModeFistAngle);
			//ui.HS_figureAngleStretch_R->setValue(newX2Suit.RightFingerAngleStretch);
				/*拇指*/
			ui.HS_thumbFigureAngleY->setValue(newX2Suit.angleAdditionEuler[KHS32_RightHandThumb1][1]);
			ui.HS_thumbFigureAngleZ->setValue(newX2Suit.angleAdditionEuler[KHS32_RightHandThumb1][2]);
		}
	}
}

void h2FingerAdjustEnhancedWidget::applyUIToConfig(MotionGloveConfigMgr& suit) const
{
	const int thumbIndex = m_bIsLeftHand ? KHS32_LeftHandThumb1 : KHS32_RightHandThumb1;
	if (!m_bIsLeftHand && !m_bIsRightHand)
	{
		return;
	}

	if (m_bIsLeftHand)
	{
		suit.LeftFingerEnhancedModeFistAngle = ui.HS_figureAngleStretch->value();
	}
	else
	{
		suit.RightFingerEnhancedModeFistAngle = ui.HS_figureAngleStretch->value();
	}

	suit.angleAdditionEuler[thumbIndex][0] = ui.HS_thumbFigureAngleX->value();
	suit.angleAdditionEuler[thumbIndex][1] = ui.HS_thumbFigureAngleY->value();
	suit.angleAdditionEuler[thumbIndex][2] = ui.HS_thumbFigureAngleZ->value();
}

bool h2FingerAdjustEnhancedWidget::eventFilter(QObject* obj, QEvent* ev)
{
	if (obj == ui.HS_figureAngleStretch && ev->type() == QEvent::Wheel)
	{
		// Ignore wheel events to prevent accidental changes by mouse wheel
		return true;
	}
	
	if (obj == ui.HS_thumbFigureAngleX && ev->type() == QEvent::Wheel)
	{
		// Ignore wheel events to prevent accidental changes by mouse wheel
		return true;
	}
	if (obj == ui.HS_thumbFigureAngleY && ev->type() == QEvent::Wheel)
	{
		// Ignore wheel events to prevent accidental changes by mouse wheel
		return true;
	}
	if (obj == ui.HS_thumbFigureAngleZ && ev->type() == QEvent::Wheel)
	{
		// Ignore wheel events to prevent accidental changes by mouse wheel
		return true;
	}


	return QWidget::eventFilter(obj, ev);
}

void h2FingerAdjustEnhancedWidget::on_PB_rotResetLockYaw_clicked()
{
	unsigned int sn = m_gloveSN;

	CoreSdk_resetHandRot_MotionVenusStandalone(sn, m_bIsLeftHand ? Side_Left : Side_Right);
}
void h2FingerAdjustEnhancedWidget::on_PB_rotResetLockYaw_undo_clicked()
{
	unsigned int sn = m_gloveSN;

	CoreSdk_resetHandRot_undo_MotionVenusStandalone(sn, m_bIsLeftHand ? Side_Left : Side_Right);
}

void h2FingerAdjustEnhancedWidget::onSliderFigureAngleStretchChanged(int value)
{
	unsigned int sn = m_gloveSN;

	float currentValue = ((float)value);
	CoreSdk_setHandEnhanceModeFingerGap_Degree(
		sn, m_bIsLeftHand ? Side_Left : Side_Right, currentValue, 0.0f, 0.0f);

	ui.LBL_figureAngleStretch->setText(QString::number(currentValue) + QObject::tr("°"));
}

void h2FingerAdjustEnhancedWidget::onSliderFigureAngleStretchReleased()
{
	unsigned int sn = m_gloveSN;

	//保存
	MotionGloveConfigMgr newX2Suit;
	bool isFind = CoreSdk_getCurrentX2SuitBySn(sn, newX2Suit);
	if (isFind)
	{
		if (m_bIsLeftHand)
		{
			newX2Suit.LeftFingerEnhancedModeFistAngle =
				ui.HS_figureAngleStretch->value();
		}
		else if (m_bIsRightHand)
		{
			newX2Suit.RightFingerEnhancedModeFistAngle =
				ui.HS_figureAngleStretch->value();
		}
		CoreSdk_updateX2SuitMgrVec(sn, newX2Suit);
	}
	else
	{
		printf("");
	}
}

void h2FingerAdjustEnhancedWidget::onSliderThumbFigureAngleZChanged(int value)
{
	unsigned int m_sn = m_gloveSN;
	QSlider* slider = qobject_cast<QSlider*>(sender());
	if (slider == ui.HS_thumbFigureAngleZ)
	{
		ui.LBL_thumbFigureAngleZ->setText(QString::number(value) + QObject::tr("°"));
	}
	else if (slider == ui.HS_thumbFigureAngleY)
	{
		ui.LBL_thumbFigureAngleY->setText(QString::number(value) + QObject::tr("°"));
	}
	else if (slider == ui.HS_thumbFigureAngleX)
	{
		ui.LBL_thumbFigureAngleX->setText(QString::number(value) + QObject::tr("°"));
	}
	else
	{

	}


	int thumbAngle[3];
	thumbAngle[0] = ui.HS_thumbFigureAngleX->value();
	thumbAngle[1] = ui.HS_thumbFigureAngleY->value();
	thumbAngle[2] = ui.HS_thumbFigureAngleZ->value();


	const Side handType = m_bIsLeftHand ? Side_Left : Side_Right;
	for (int axis = 0; axis < 3; ++axis)
	{
		CoreSdk_setHandThumbGap_Degree(m_sn, handType, axis, static_cast<float>(thumbAngle[axis]));
	}
}

void h2FingerAdjustEnhancedWidget::onSliderThumbFigureAngleZReleased()
{
	unsigned int m_sn = m_gloveSN;
	//这里写入h2glove的序列号
	MotionGloveConfigMgr newX2Suit;
	bool isFind = CoreSdk_getCurrentX2SuitBySn(m_sn, newX2Suit);
	if (isFind)
	{
		if (m_bIsLeftHand)
		{
			/*拇指*/
			newX2Suit.angleAdditionEuler[KHS32_LeftHandThumb1][0] =
				ui.HS_thumbFigureAngleX->value();
			newX2Suit.angleAdditionEuler[KHS32_LeftHandThumb1][1] =
				ui.HS_thumbFigureAngleY->value();
			newX2Suit.angleAdditionEuler[KHS32_LeftHandThumb1][2] =
				ui.HS_thumbFigureAngleZ->value();
		}
		else if (m_bIsRightHand)
		{
			/*拇指*/
			newX2Suit.angleAdditionEuler[KHS32_RightHandThumb1][0] =
				ui.HS_thumbFigureAngleX->value();
			newX2Suit.angleAdditionEuler[KHS32_RightHandThumb1][1] =
				ui.HS_thumbFigureAngleY->value();
			newX2Suit.angleAdditionEuler[KHS32_RightHandThumb1][2] =
				ui.HS_thumbFigureAngleZ->value();
		}

		CoreSdk_updateX2SuitMgrVec(m_sn, newX2Suit);
	}
	else
	{
		printf("");
	}
}

std::string h2FingerAdjustEnhancedWidget::GetLocalDllDirectory()
{
	std::string ret;
#ifdef _WIN32
// 创建一个足够大的字符数组来保存路径
	char dllPath[260] = { 0 };
	HMODULE hModule = GetModuleHandle(NULL);
	if (hModule != NULL)
	{
		if (GetModuleFileNameA(hModule, dllPath, sizeof(dllPath)))
		{
			std::string ws(dllPath);
			size_t pos = ws.find_last_of("\\");
			if (pos != std::string::npos)
			{
				// Extract the directory part of the path
				ws = ws.substr(0, pos);
			}
			ret = ws;
			//std::cout << "DLL Path: " << dllPath << std::endl;
		}
		else
		{
			//std::cerr << "Failed to get DLL path." << std::endl;
		}
	}
	else
	{
		//std::cerr << "Failed to get module handle." << std::endl;
	}
#else

#endif
	
	return ret;
}

void h2FingerAdjustEnhancedWidget::setupLanguageChangeConnection()
{
	for (int i = 0; i < QCoreApplication::instance()->children().size(); ++i)
	{
		QObject *obj = QCoreApplication::instance()->children()[i];
		if (obj && obj->inherits("LanguageManager"))
		{
			connect(obj, SIGNAL(languageChanged(QString)), this, SLOT(retranslateUI()));
			break;
		}
	}
}

void h2FingerAdjustEnhancedWidget::retranslateUI()
{
	if (&ui)
	{
		QString lang = m_language;  // Use stored language instead of QMetaObject lookup
		QString handTitle;
		if (m_bIsRightHand)
		{
			handTitle = (lang == "en") ? "Right Hand" : "右手";
		}
		else
		{
			handTitle = (lang == "en") ? "Left Hand" : "左手";
		}

		if (lang == "en") {
			ui.GBX_fingerAngleLockYaw->setTitle(handTitle);
			ui.label_10->setText("Fist Finger\nAngle");
			ui.label->setText("Thumb Angle");
			ui.PB_rotResetLockYaw->setText("Reset Hand Angle");
		} else {
			ui.GBX_fingerAngleLockYaw->setTitle(handTitle);
			ui.label_10->setText("握拳指尖\n角度");
			ui.label->setText("拇指角度");
			ui.PB_rotResetLockYaw->setText("重置手背角度");
		}
	}
}

void h2FingerAdjustEnhancedWidget::setLanguage(const QString& lang)
{
	m_language = lang;
	retranslateUI();
}
