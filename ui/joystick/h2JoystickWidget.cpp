/**
 * @file  h2JoystickWidget.cpp
 * @brief 摇杆综合面板控件的实现。
 * @ingroup h2ui
 * @version 1.0.0
 *
 * @details
 * 通过 MotionGloveLLSDK 读写设备配置；依赖 uic 生成的 ui_*.h。
 * 函数级说明见对应头文件，此处不再重复 @param / @return。
 */

//#include "stdafx.h"
#pragma execution_character_set("utf-8")

#include "h2JoystickWidget.h"
#include "ui_h2JoystickWidget.h"
#include <QtCore/QTimer>
#include <iostream>
#include <sstream>
#include <iomanip> // 包含 std::setprecision 的头文件
#include "motionGloveSDK.h"

h2JoystickWidget::h2JoystickWidget(QWidget* parent)
	: QWidget(parent)
{
	ui = new Ui::h2JoystickWidget();
	ui->setupUi(this);

	pbStylesheetGreen = "QLabel{border-radius:5px;background-color: rgb(" +
		QString::number(0) + "," +
		QString::number(255) + "," +
		QString::number(0) + ");}";
	pbStylesheetRed = "QLabel{border-radius:5px;background-color: rgb(" +
		QString::number(255) + "," +
		QString::number(0) + "," +
		QString::number(0) + ");}";
	if (m_isIndexSimuDebug)
	{
		ui->PB_indexSimuDebug_LH->setVisible(true);
	}
	else
	{
		ui->PB_indexSimuDebug_LH->setVisible(false);
	}
	QObject::connect(ui->HS_JSDeadZone_LH, SIGNAL(valueChanged(int)), this, SLOT(onHS_JSDeadZone_LH_Changed(int)));
	QObject::connect(ui->HS_JSDeadZone_LH, SIGNAL(sliderReleased()), this, SLOT(onHS_JSDeadZone_LH_Released()));


}

h2JoystickWidget::~h2JoystickWidget()
{
	delete ui;
}

void h2JoystickWidget::setIsLeftHand(bool val)
{
	m_bIsLeftHand = val;
	ui->GBX_joyKey->setTitle(QObject::tr(""));

	h2FingerClose* lc = ui->WIG_close_LH;
	lc->setIsLeftHand();
}

void h2JoystickWidget::setIsRightHand(bool val)
{
	m_bIsRightHand = val;
	ui->GBX_joyKey->setTitle(QObject::tr(""));

	h2FingerClose* lc = ui->WIG_close_LH;
	lc->setIsRightHand();
}

void h2JoystickWidget::setIsEnable(bool val)
{
	val = true;
	m_bIsEnable = val;

	ui->GBX_joyKey->setEnabled(val);
	if(val)
	{
		ui->WIG_jsLeftHand->setEnabled(true);
		ui->WIG_abxyLeftHand->setEnabled(true);
		ui->LBL_JS_X_LH->setEnabled(true);
		ui->LBL_JS_Y_LH->setEnabled(true);
		ui->HS_JSDeadZone_LH->setEnabled(true);
		ui->LBL_JSDeadZone_LH->setEnabled(true);
		//ui->WIG_close_LH->setEnabled(true);

	}
	else
	{
		ui->WIG_jsLeftHand->setEnabled(false);
		ui->WIG_abxyLeftHand->setEnabled(false);
		ui->LBL_JS_X_LH->setEnabled(false);
		ui->LBL_JS_Y_LH->setEnabled(false);
		ui->HS_JSDeadZone_LH->setEnabled(false);
		ui->LBL_JSDeadZone_LH->setEnabled(false);
		//ui->WIG_close_LH->setEnabled(false);
	}


	if (val)
	{
		startUpdateUITimer();
	}
	else
	{
		stopUpdateUITimer();
	}
}

void h2JoystickWidget::setIsJoyStickExist(bool val)
{
	m_bJoyStickExist = val;

	if(val)
	{
		ui->WIG_jsLeftHand->setEnabled(true);
		ui->WIG_abxyLeftHand->setEnabled(true);
		ui->LBL_JS_X_LH->setEnabled(true);
		ui->LBL_JS_Y_LH->setEnabled(true);
		ui->HS_JSDeadZone_LH->setEnabled(true);
		ui->LBL_JSDeadZone_LH->setEnabled(true);
		ui->WIG_close_LH->setEnabled(true);

	}
	else
	{
		ui->WIG_jsLeftHand->setEnabled(false);
		ui->WIG_abxyLeftHand->setEnabled(false);
		ui->LBL_JS_X_LH->setEnabled(false);
		ui->LBL_JS_Y_LH->setEnabled(false);
		ui->HS_JSDeadZone_LH->setEnabled(false);
		ui->LBL_JSDeadZone_LH->setEnabled(false);
		ui->WIG_close_LH->setEnabled(true);

	}
}

void h2JoystickWidget::readGloveConfigFileToUI(void)
{
	unsigned int m_sn = m_gloveSN;
	/*加载配置文件中的配置*/
	KHHS32JoystickMessage_TypeDef newX2Suit;
	bool isFind = CoreSdk_getJoystickBySn(m_sn, newX2Suit);
	if (!isFind)
		return;

	{
		//配置文件中的死区 读到界面上
		int lhdz = std::round(newX2Suit.joystick_LH.DeadZonePercent);
		int rhdz = std::round(newX2Suit.joystick_RH.DeadZonePercent);
		if (m_bIsLeftHand)
		{
			ui->HS_JSDeadZone_LH->setValue(lhdz);

		}
		else if (m_bIsRightHand)
		{
			ui->HS_JSDeadZone_LH->setValue(rhdz);

		}

	}
	//设置死区 将界面上的值 设置到SDK之中
	{
		int deadZone_LH = ui->HS_JSDeadZone_LH->value();
		ui->LBL_JSDeadZone_LH->setText(QString::number(deadZone_LH) + "%");
		CoreSdk_setJoystick_deadzone(m_sn, m_bIsLeftHand ? Side_Left : Side_Right, deadZone_LH);
	}

}

void h2JoystickWidget::onH2JoystickTimer()
{
	if (!m_bIsEnable)
	{
		return;
	}
	unsigned int sn = m_gloveSN;
	MotionGlove_DeviceAllStatus allStatus = {};
	CoreSdk_getDeviceStatus(sn, &allStatus);
	MotionGlove_DeviceStatus status = {};

	if (m_bIsLeftHand)
	{
		status = allStatus.leftHand;
	}
	else if (m_bIsRightHand)
	{
		status = allStatus.rightHand;
	}
	const bool isHandOnline = (status.isOnline != 0);
	h2JoyStickPadWidget* lj = ui->WIG_jsLeftHand;
	if (isHandOnline)
	{
		float jsadjust_x = 0;
		float jsadjust_y = 0;
		const Side handType = m_bIsLeftHand ? Side_Left : Side_Right;
		CoreSdk_getJoystick_xy(sn, handType, &jsadjust_x, &jsadjust_y);
		if (handType == Side_Right)
		{
			jsadjust_x = -jsadjust_x;
			jsadjust_y = -jsadjust_y;
		}

		lj->setXY(jsadjust_x, jsadjust_y);

		{
			std::ostringstream oss;
			// std::fixed 表示使用定点格式，不使用科学计数法
			// std::setprecision(4) 表示小数点后 4 位
			oss << std::fixed << std::setprecision(4) << jsadjust_x;
			ui->LBL_JS_X_LH->setText(QString::fromStdString(oss.str()));
		}
		{
			std::ostringstream oss;
			// std::fixed 表示使用定点格式，不使用科学计数法
			// std::setprecision(4) 表示小数点后 4 位
			oss << std::fixed << std::setprecision(4) << jsadjust_y;
			ui->LBL_JS_Y_LH->setText(QString::fromStdString(oss.str()));
		}
	}
	else
	{
		lj->setXY(0, 0);
	}

	{
		bool leftHandConnected = false;
		bool rightHandConnected = false;
		CoreSdk_getOpenGloveStatus(sn,
			&leftHandConnected,
			&rightHandConnected
		);

		if (leftHandConnected || rightHandConnected)
		{
			ui->LBL_openGloveStatus_LH->setStyleSheet(pbStylesheetGreen);
			ui->LBL_openGloveStatus_LH->setText("已连接");
		}
		else
		{
			ui->LBL_openGloveStatus_LH->setStyleSheet(pbStylesheetRed);
			ui->LBL_openGloveStatus_LH->setText("未连接");
		}
	}

	{
		h2JoyStickPadWidget* lj = ui->WIG_jsLeftHand;
		h2JoystickABXY* lb = ui->WIG_abxyLeftHand;
		h2FingerClose* lc = ui->WIG_close_LH;

		//////
		if (isHandOnline)
		{
			const Side handType = m_bIsLeftHand ? Side_Left : Side_Right;
			JoystickKeyStatus keyStatus = JoystickKeyStatus_None;
			if (CoreSdk_getJoystick_KeyStatus(sn, handType, &keyStatus) != 0)
			{
				keyStatus = JoystickKeyStatus_None;
			}
			lj->setJoyStickDown((keyStatus & JoystickKeyStatus_JoyStickDown) != 0);
			lb->setIsXDown((keyStatus & JoystickKeyStatus_X) != 0);
			lb->setIsYDown((keyStatus & JoystickKeyStatus_Y) != 0);
			lb->setIsADown((keyStatus & JoystickKeyStatus_A) != 0);
			lb->setIsBDown((keyStatus & JoystickKeyStatus_B) != 0);


			FingerTouchStatus touchStatus = FingerTouchStatus_None;
			if (CoreSdk_getJoystick_isThumbTouch(sn, handType, &touchStatus) != 0)
			{
				touchStatus = FingerTouchStatus_None;
			}
			const FingerTouchStatus touchMask = touchStatus;
			lc->setIsFinger2Close((touchMask & FingerTouchStatus_Index) != 0);
			lc->setIsFinger3Close((touchMask & FingerTouchStatus_Middle) != 0);
			lc->setIsFinger4Close((touchMask & FingerTouchStatus_Ring) != 0);
			lc->setIsFinger5Close((touchMask & FingerTouchStatus_Pinky) != 0);

			IndexSimuStatus indexStatus = IndexSimuStatus_None;
			if (CoreSdk_getIndexSimu_Status(sn, handType, &indexStatus) != 0)
			{
				indexStatus = IndexSimuStatus_None;
			}
			lc->setIsTrigger((indexStatus & IndexSimuStatus_Trigger) != 0);
			lc->setIsGrab((indexStatus & IndexSimuStatus_Grab) != 0);
			lc->setIsPinch((indexStatus & IndexSimuStatus_Pinch) != 0);
			lc->setIsMenu((indexStatus & IndexSimuStatus_Menu) != 0);

		}
		else
		{
			lj->setJoyStickDown(false);
			lb->setIsADown(false);
			lb->setIsBDown(false);
			lb->setIsXDown(false);
			lb->setIsYDown(false);

			lc->setIsFinger2Close(false);
			lc->setIsFinger3Close(false);
			lc->setIsFinger4Close(false);
			lc->setIsFinger5Close(false);
			lc->setIsTrigger(false);
			lc->setIsGrab(false);
			lc->setIsPinch(false);
			lc->setIsMenu(false);
		}


		lb->updateUI();
		lc->updateUI();
	}
}

void h2JoystickWidget::onHS_JSDeadZone_LH_Changed(int value)
{
	int deadZone_LH = ui->HS_JSDeadZone_LH->value();
	ui->LBL_JSDeadZone_LH->setText(QString::number(deadZone_LH) + "%");
	CoreSdk_setJoystick_deadzone(m_gloveSN, m_bIsLeftHand ? Side_Left : Side_Right, deadZone_LH);
}

void h2JoystickWidget::onHS_JSDeadZone_LH_Released()
{
	//保存
	KHHS32JoystickMessage_TypeDef newX2Suit;
	bool isFind = CoreSdk_getJoystickBySn(m_gloveSN, newX2Suit);
	if (isFind)
	{
		if (m_bIsLeftHand)
		{
			newX2Suit.joystick_LH.DeadZonePercent =
				ui->HS_JSDeadZone_LH->value();
		}
		else if (m_bIsRightHand)
		{
			newX2Suit.joystick_RH.DeadZonePercent =
				ui->HS_JSDeadZone_LH->value();
		}
		CoreSdk_updateJoystickVec(m_gloveSN, newX2Suit);
	}
	else
	{
		printf(" ");
	}
}

void h2JoystickWidget::on_PB_openOpenGlove_clicked(void)
{
	 CoreSdk_setOpenGloveEnable(
		 m_gloveSN,
		true,true
	);
}

void h2JoystickWidget::on_PB_closeOpenGlove_clicked(void)
{
	CoreSdk_setOpenGloveEnable(
		m_gloveSN,
		false, false
	);
}

void h2JoystickWidget::startUpdateUITimer(void)
{
	if (h2JoyStickTimer == nullptr)
		h2JoyStickTimer = new QTimer(this);

	if (h2JoyStickTimer->isActive())
	{
		return;
	}

	QObject::connect(h2JoyStickTimer, SIGNAL(timeout()), this, SLOT(onH2JoystickTimer()));
	h2JoyStickTimer->start(1000 / h2JoyStickTimerHz);
}

void h2JoystickWidget::stopUpdateUITimer(void)
{
	if (h2JoyStickTimer->isActive())
	{

	}
	else
	{
		return;
	}

	QObject::disconnect(h2JoyStickTimer, SIGNAL(timeout()), this, SLOT(onH2JoystickTimer()));
	h2JoyStickTimer->stop();
}
