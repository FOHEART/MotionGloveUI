/**
 * @file  h2FingerAdjustFreeModeWidget.cpp
 * @brief 手指角度调节（自由模式）面板控件的实现。
 * @ingroup h2ui
 * @version 1.0.0
 *
 * @details
 * 多语言切换由 LanguageManager 的 languageChanged 信号驱动；控件样式统一由 CarbonUIClass 提供；通过 MotionGloveLLSDK 读写设备配置；界面布局由同名 .ui 文件生成。
 * 函数级说明见对应头文件，此处不再重复 @param / @return。
 */

//#include "stdafx.h"
#pragma execution_character_set("utf-8")
#include "h2FingerAdjustFreeModeWidget.h"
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

h2FingerAdjustFreeModeWidget::h2FingerAdjustFreeModeWidget(QWidget* parent)
	: QWidget(parent)
{
	ui.setupUi(this);
	CarbonUIClass::setWidgetLabelsStyleRecursively(this);
	// install event filter to block wheel events on the stretch slider
	ui.HS_thumbFigureAngleX->installEventFilter(this);
	ui.HS_thumbFigureAngleY->installEventFilter(this);
	ui.HS_thumbFigureAngleZ->installEventFilter(this);

	CarbonUIQPushButton::applyStyle(ui.PB_rotResetFingerFreeMode, CarbonUIQPushButton::Shape_RoundAll);
	CarbonUIQPushButton::applyStyle(ui.PB_rotResetFingerFreeMode_undo, CarbonUIQPushButton::Shape_RoundAll);
	CarbonUIQPushButton::applyStyle(ui.PB_rotResetHandFreeMode, CarbonUIQPushButton::Shape_RoundAll);
	CarbonUIQPushButton::applyStyle(ui.PB_rotResetHandFreeMode_undo, CarbonUIQPushButton::Shape_RoundAll);

	
		
	setIsEnable(false);

	{
		// 撤销按钮只显示圆圈式撤销符号（↺ U+21BA），不再显示文字；用途由 tooltip 说明。
		// 固定 30×30 正方形，配合 Shape_RoundAll 的 10px 圆角呈圆角正方形。
		const QSize undoButtonSize(30, 30);
		QFont undoFont = ui.PB_rotResetFingerFreeMode_undo->font();
		undoFont.setPointSize(12);
		ui.PB_rotResetFingerFreeMode_undo->setFont(undoFont);
		ui.PB_rotResetFingerFreeMode_undo->setFixedSize(undoButtonSize);
		ui.PB_rotResetFingerFreeMode_undo->setText(QString(1, QChar(0x21BA)));
		ui.PB_rotResetFingerFreeMode_undo->setToolTip(QObject::tr("撤销重置"));
		ui.PB_rotResetHandFreeMode_undo->setFont(undoFont);
		ui.PB_rotResetHandFreeMode_undo->setFixedSize(undoButtonSize);
		ui.PB_rotResetHandFreeMode_undo->setText(QString(1, QChar(0x21BA)));
		ui.PB_rotResetHandFreeMode_undo->setToolTip(QObject::tr("撤销重置"));
	}
	//隐藏拇指x z的设置
	ui.HS_thumbFigureAngleX->hide();
	ui.LBL_thumbFigureAngleX->hide();
	//ui.HS_thumbFigureAngleY->hide();
	//ui.LBL_thumbFigureAngleY->hide();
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

h2FingerAdjustFreeModeWidget::~h2FingerAdjustFreeModeWidget()
{
}

void h2FingerAdjustFreeModeWidget::ensureCollapserInstalled()
{
	if (m_collapserInstalled)
	{
		return;
	}

	QGroupBoxCollapser::installIntoGroupBox(ui.GBX_fingerAngleFree, 0, true);
	m_collapserInstalled = true;
}

void h2FingerAdjustFreeModeWidget::setIsLeftHand(bool val)
{
	m_bIsLeftHand = val;
	m_bIsRightHand = !val;
	retranslateUI();
	ensureCollapserInstalled();
}

void h2FingerAdjustFreeModeWidget::setIsRightHand(bool val)
{
	m_bIsRightHand = val;
	m_bIsLeftHand = !val;
	retranslateUI();
	ensureCollapserInstalled();
}

void h2FingerAdjustFreeModeWidget::setIsEnable(bool val)
{
	m_bIsEnable = val;
	ui.GBX_fingerAngleFree->setEnabled(val);
}

void h2FingerAdjustFreeModeWidget::readGloveConfigFileToUI(void)
{
	MotionGloveConfigMgr newX2Suit;
	unsigned int sn = m_gloveSN;
	//m_x2SuitMgr = ((x2SuitMgr *)(MCAPP::Ins()->g_x2SuitMgr));
	bool isFind = CoreSdk_getCurrentX2SuitBySn(sn, newX2Suit);
	if (isFind)
	{
		if (m_bIsLeftHand)
		{
			/*指尖活动量*/
			//ui.HS_figureAngleStretch->setValue(newX2Suit.LeftFingerAngleStretch);
			//ui.HS_figureAngleStretch_R->setValue(newX2Suit.RightFingerAngleStretch);
				/*拇指*/
			ui.HS_thumbFigureAngleY->setValue(newX2Suit.angleAdditionEuler[KHS32_LeftHandThumb1][1]);
			ui.HS_thumbFigureAngleZ->setValue(newX2Suit.angleAdditionEuler[KHS32_LeftHandThumb1][2]);
		}
		else if (m_bIsRightHand)
		{
			/*指尖活动量*/
			//ui.HS_figureAngleStretch->setValue(newX2Suit.RightFingerAngleStretch);
			//ui.HS_figureAngleStretch_R->setValue(newX2Suit.RightFingerAngleStretch);
				/*拇指*/
			ui.HS_thumbFigureAngleY->setValue(newX2Suit.angleAdditionEuler[KHS32_RightHandThumb1][1]);
			ui.HS_thumbFigureAngleZ->setValue(newX2Suit.angleAdditionEuler[KHS32_RightHandThumb1][2]);
		}

	}
}

void h2FingerAdjustFreeModeWidget::applyUIToConfig(MotionGloveConfigMgr& suit) const
{
	if (m_bIsLeftHand)
	{
		suit.angleAdditionEuler[KHS32_LeftHandThumb1][0] = ui.HS_thumbFigureAngleX->value();
		suit.angleAdditionEuler[KHS32_LeftHandThumb1][1] = ui.HS_thumbFigureAngleY->value();
		suit.angleAdditionEuler[KHS32_LeftHandThumb1][2] = ui.HS_thumbFigureAngleZ->value();
	}
	else if (m_bIsRightHand)
	{
		suit.angleAdditionEuler[KHS32_RightHandThumb1][0] = ui.HS_thumbFigureAngleX->value();
		suit.angleAdditionEuler[KHS32_RightHandThumb1][1] = ui.HS_thumbFigureAngleY->value();
		suit.angleAdditionEuler[KHS32_RightHandThumb1][2] = ui.HS_thumbFigureAngleZ->value();
	}
}

bool h2FingerAdjustFreeModeWidget::eventFilter(QObject* obj, QEvent* ev){
	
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

void h2FingerAdjustFreeModeWidget::on_PB_rotResetFingerFreeMode_clicked() const
{
	unsigned int sn = m_gloveSN;
	CoreSdk_resetHandFingerRot_MotionVenusStandalone(sn, m_bIsLeftHand ? Side_Left : Side_Right);
}

void h2FingerAdjustFreeModeWidget::on_PB_rotResetFingerFreeMode_undo_clicked() const
{
	unsigned int sn = m_gloveSN;
	CoreSdk_resetHandFingerRot_undo_MotionVenusStandalone(sn, m_bIsLeftHand ? Side_Left : Side_Right);
}

void h2FingerAdjustFreeModeWidget::on_PB_rotResetHandFreeMode_clicked() const
{
	unsigned int sn = m_gloveSN;
	CoreSdk_resetHandRot_MotionVenusStandalone(sn, m_bIsLeftHand ? Side_Left : Side_Right);
}

void h2FingerAdjustFreeModeWidget::on_PB_rotResetHandFreeMode_undo_clicked() const
{
	unsigned int sn = m_gloveSN;
	CoreSdk_resetHandRot_undo_MotionVenusStandalone(sn, m_bIsLeftHand ? Side_Left : Side_Right);
}

std::string h2FingerAdjustFreeModeWidget::GetLocalDllDirectory()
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
// void h2FingerAdjustFreeModeWidget::onSliderThumbFigureAngleXChanged(int value)
// {
// 
// }

// void h2FingerAdjustFreeModeWidget::onSliderThumbFigureAngleXReleased()
// {
// 
// }

// void h2FingerAdjustFreeModeWidget::onSliderThumbFigureAngleYChanged(int value)
// {
// 	
// }

// void h2FingerAdjustFreeModeWidget::onSliderThumbFigureAngleYReleased()
// {
// 	
// }

void h2FingerAdjustFreeModeWidget::onSliderThumbFigureAngleZChanged(int value)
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

void h2FingerAdjustFreeModeWidget::onSliderThumbFigureAngleZReleased()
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

void h2FingerAdjustFreeModeWidget::setupLanguageChangeConnection()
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

void h2FingerAdjustFreeModeWidget::retranslateUI()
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
			ui.GBX_fingerAngleFree->setTitle(handTitle);
			ui.label->setText("Thumb Angle");
			ui.PB_rotResetFingerFreeMode->setText("Reset Finger Angle");
			ui.PB_rotResetHandFreeMode->setText("Reset Hand Back Angle");
			// 撤销按钮维持圆圈符号，只更新 tooltip
			ui.PB_rotResetFingerFreeMode_undo->setToolTip("Undo Reset");
			ui.PB_rotResetHandFreeMode_undo->setToolTip("Undo Reset");
		} else {
			ui.GBX_fingerAngleFree->setTitle(handTitle);
			ui.label->setText("拇指角度");
			ui.PB_rotResetFingerFreeMode->setText("重置手指角度");
			ui.PB_rotResetHandFreeMode->setText("重置手背角度");
			ui.PB_rotResetFingerFreeMode_undo->setToolTip("撤销重置");
			ui.PB_rotResetHandFreeMode_undo->setToolTip("撤销重置");
		}
	}
}

void h2FingerAdjustFreeModeWidget::setLanguage(const QString& lang)
{
	m_language = lang;
	retranslateUI();
}