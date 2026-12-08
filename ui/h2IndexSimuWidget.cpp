/**
 * @file  h2IndexSimuWidget.cpp
 * @brief 手指索引仿真面板控件的实现。
 * @ingroup h2ui
 * @version 1.0.0
 *
 * @details
 * 通过 MotionGloveLLSDK 读写设备配置；界面布局由同名 .ui 文件生成。
 * 函数级说明见对应头文件，此处不再重复 @param / @return。
 */

//#include "stdafx.h"
#include "h2IndexSimuWidget.h"
#include "motionGloveSDK.h"

h2IndexSimuWidget::h2IndexSimuWidget(QWidget *parent)
	: QWidget(parent)
{
	ui.setupUi(this);
	QObject::connect(ui.CBX_leftHandEn, SIGNAL(toggled(bool)), this, SLOT(onLeftHandEn(bool)));
	QObject::connect(ui.CBX_rightHandEn, SIGNAL(toggled(bool)), this, SLOT(onRightHandEn(bool)));


	QObject::connect(ui.HS_thumb1_LH, SIGNAL(valueChanged(int)), this, SLOT(onHS_thumb1_LHChanged(int)));
	QObject::connect(ui.HS_thumb2_LH, SIGNAL(valueChanged(int)), this, SLOT(onHS_thumb1_LHChanged(int)));
	QObject::connect(ui.HS_thumb3_LH, SIGNAL(valueChanged(int)), this, SLOT(onHS_thumb1_LHChanged(int)));


	QObject::connect(ui.HS_index1_LH, SIGNAL(valueChanged(int)), this, SLOT(onHS_thumb1_LHChanged(int)));
	QObject::connect(ui.HS_index2_LH, SIGNAL(valueChanged(int)), this, SLOT(onHS_thumb1_LHChanged(int)));
	QObject::connect(ui.HS_index3_LH, SIGNAL(valueChanged(int)), this, SLOT(onHS_thumb1_LHChanged(int)));


	QObject::connect(ui.HS_middle1_LH, SIGNAL(valueChanged(int)), this, SLOT(onHS_thumb1_LHChanged(int)));
	QObject::connect(ui.HS_middle2_LH, SIGNAL(valueChanged(int)), this, SLOT(onHS_thumb1_LHChanged(int)));
	QObject::connect(ui.HS_middle3_LH, SIGNAL(valueChanged(int)), this, SLOT(onHS_thumb1_LHChanged(int)));


	QObject::connect(ui.HS_ring1_LH, SIGNAL(valueChanged(int)), this, SLOT(onHS_thumb1_LHChanged(int)));
	QObject::connect(ui.HS_ring2_LH, SIGNAL(valueChanged(int)), this, SLOT(onHS_thumb1_LHChanged(int)));
	QObject::connect(ui.HS_ring3_LH, SIGNAL(valueChanged(int)), this, SLOT(onHS_thumb1_LHChanged(int)));


	QObject::connect(ui.HS_pinky1_LH, SIGNAL(valueChanged(int)), this, SLOT(onHS_thumb1_LHChanged(int)));
	QObject::connect(ui.HS_pinky2_LH, SIGNAL(valueChanged(int)), this, SLOT(onHS_thumb1_LHChanged(int)));
	QObject::connect(ui.HS_pinky3_LH, SIGNAL(valueChanged(int)), this, SLOT(onHS_thumb1_LHChanged(int)));
}

h2IndexSimuWidget::~h2IndexSimuWidget()
{
}

void h2IndexSimuWidget::updateUI()
{
	if (CoreSdk_getSimulatorValveIndex_En(m_sn, Side_Left))
	{
		ui.CBX_leftHandEn->setChecked(true);
	}
	else
	{
		ui.CBX_leftHandEn->setChecked(false);
	}

	if (CoreSdk_getSimulatorValveIndex_En(m_sn, Side_Right))
	{
		ui.CBX_rightHandEn->setChecked(true);
	}
	else
	{
		ui.CBX_rightHandEn->setChecked(false);
	}
}

void h2IndexSimuWidget::onLeftHandEn(bool bCheck)
{
	CoreSdk_setSimulatorValveIndex_En(m_sn, Side_Left, bCheck);
	if (bCheck)
	{
		ui.HS_thumb1_LH->setEnabled(false);
		ui.HS_thumb2_LH->setEnabled(false);
		ui.HS_thumb3_LH->setEnabled(false);

		ui.HS_index1_LH->setEnabled(false);
		ui.HS_index2_LH->setEnabled(false);
		ui.HS_index3_LH->setEnabled(false);

		ui.HS_middle1_LH->setEnabled(false);
		ui.HS_middle2_LH->setEnabled(false);
		ui.HS_middle3_LH->setEnabled(false);

		ui.HS_ring1_LH->setEnabled(false);
		ui.HS_ring2_LH->setEnabled(false);
		ui.HS_ring3_LH->setEnabled(false);

		ui.HS_pinky1_LH->setEnabled(false);
		ui.HS_pinky2_LH->setEnabled(false);
		ui.HS_pinky3_LH->setEnabled(false);
	}
	else
	{
		ui.HS_thumb1_LH->setEnabled(true);
		ui.HS_thumb2_LH->setEnabled(true);
		ui.HS_thumb3_LH->setEnabled(true);

		ui.HS_index1_LH->setEnabled(true);
		ui.HS_index2_LH->setEnabled(true);
		ui.HS_index3_LH->setEnabled(true);

		ui.HS_middle1_LH->setEnabled(true);
		ui.HS_middle2_LH->setEnabled(true);
		ui.HS_middle3_LH->setEnabled(true);

		ui.HS_ring1_LH->setEnabled(true);
		ui.HS_ring2_LH->setEnabled(true);
		ui.HS_ring3_LH->setEnabled(true);

		ui.HS_pinky1_LH->setEnabled(true);
		ui.HS_pinky2_LH->setEnabled(true);
		ui.HS_pinky3_LH->setEnabled(true);
	}
}

void h2IndexSimuWidget::onRightHandEn(bool bCheck)
{
	CoreSdk_setSimulatorValveIndex_En(m_sn, Side_Right, bCheck);

}

void h2IndexSimuWidget::onHS_thumb1_LHChanged(int val)
{
	getUIValue_LeftHand();
}

void h2IndexSimuWidget::getUIValue_LeftHand(void)
{
	CoreSdk_setSimulatorValveIndex_setValue(m_sn, Side_Left, 0, static_cast<float>(ui.HS_thumb1_LH->value()) / 100);
	CoreSdk_setSimulatorValveIndex_setValue(m_sn, Side_Left, 1, static_cast<float>(ui.HS_thumb2_LH->value()) / 100);
	CoreSdk_setSimulatorValveIndex_setValue(m_sn, Side_Left, 2, static_cast<float>(ui.HS_thumb3_LH->value()) / 100);


	CoreSdk_setSimulatorValveIndex_setValue(m_sn, Side_Left, 3, static_cast<float>(ui.HS_index1_LH->value()) / 100);
	CoreSdk_setSimulatorValveIndex_setValue(m_sn, Side_Left, 4, static_cast<float>(ui.HS_index2_LH->value()) / 100);
	CoreSdk_setSimulatorValveIndex_setValue(m_sn, Side_Left, 5, static_cast<float>(ui.HS_index3_LH->value()) / 100);

	CoreSdk_setSimulatorValveIndex_setValue(m_sn, Side_Left, 6, static_cast<float>(ui.HS_middle1_LH->value()) / 100);
	CoreSdk_setSimulatorValveIndex_setValue(m_sn, Side_Left, 7, static_cast<float>(ui.HS_middle2_LH->value()) / 100);
	CoreSdk_setSimulatorValveIndex_setValue(m_sn, Side_Left, 8, static_cast<float>(ui.HS_middle3_LH->value()) / 100);

	CoreSdk_setSimulatorValveIndex_setValue(m_sn, Side_Left, 9, static_cast<float>(ui.HS_ring1_LH->value()) / 100);
	CoreSdk_setSimulatorValveIndex_setValue(m_sn, Side_Left, 10, static_cast<float>(ui.HS_ring2_LH->value()) / 100);
	CoreSdk_setSimulatorValveIndex_setValue(m_sn, Side_Left, 11, static_cast<float>(ui.HS_ring3_LH->value()) / 100);

	CoreSdk_setSimulatorValveIndex_setValue(m_sn, Side_Left, 12, static_cast<float>(ui.HS_pinky1_LH->value()) / 100);
	CoreSdk_setSimulatorValveIndex_setValue(m_sn, Side_Left, 13, static_cast<float>(ui.HS_pinky2_LH->value()) / 100);
	CoreSdk_setSimulatorValveIndex_setValue(m_sn, Side_Left, 14, static_cast<float>(ui.HS_pinky3_LH->value()) / 100);
}
