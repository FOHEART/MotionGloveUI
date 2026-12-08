/**
 * @file  h2StreamConfigWidget_ui_test.cpp
 * @brief 「转发格式」页签骨骼段数分组的 QtTest 界面用例实现。
 * @ingroup h2tests
 *
 * @details 用例意图写在每个槽函数上方的 Doxygen 块里；断言口径见函数体注释。
 */

#include "h2StreamConfigWidget_ui_test.h"

#include <QGroupBox>
#include <QLabel>
#include <QLayout>
#include <QRadioButton>
#include <QWidget>

#include <QtTest/QtTest>

namespace
{

/// 骨骼段数分组的 objectName，见 ui/steamvr/h2StreamConfigWidget.ui。
const char kFormatGroupName[] = "GBX_skeletonFormat";

/// 唯一骨骼段数选项的 objectName，见 ui/steamvr/h2StreamConfigWidget.ui。
const char kFormat42Name[] = "RB_skeleton42";

/// 已移除的两个旧选项，只用来断言界面上确实不存在了。
const char kRemovedFormat32Name[] = "RB_skeleton32";
const char kRemovedFormatOpenXRName[] = "RB_skeletonOpenXR";

/// 被移除的旧提示标签的 objectName（现在只用来断言"确实不存在了"）。
const char kRemovedHintLabelName[] = "LBL_skeleton_hint";

/// 相邻分组，用来断言新分组的插入位置。
const char kDisplacementGroupName[] = "GBX_loc";
const char kRotationGroupName[] = "GBX_rot";

/// 取具名子控件；取不到时返回 nullptr，由调用方用 QVERIFY2 给出可读诊断。
template <typename T>
T* child(h2StreamConfigWidget* widget, const char* name)
{
    if (!widget)
    {
        return nullptr;
    }
    return widget->findChild<T*>(QLatin1String(name));
}

} // namespace

h2StreamConfigWidgetUiTest::~h2StreamConfigWidgetUiTest() = default;

void h2StreamConfigWidgetUiTest::initTestCase()
{
    m_archive.initTestCase();
    CoreSdk_getGloveStreamConfig(&m_originalConfig);
}

void h2StreamConfigWidgetUiTest::init()
{
    rebuildWidget();
    QVERIFY2(m_widget != nullptr, "无法构造 h2StreamConfigWidget");
    QVERIFY(QTest::qWaitForWindowExposed(m_widget.data()));
}

void h2StreamConfigWidgetUiTest::cleanup()
{
    if (QTest::currentTestFailed())
    {
        m_archive.captureOnFailure(m_widget.data());
    }
    m_widget.reset();
}

void h2StreamConfigWidgetUiTest::cleanupTestCase()
{
    // 用例里会改动全局流配置，跑完还原成进入测试前的样子，避免影响后续用例类
    CoreSdk_setGloveStreamConfig(m_originalConfig);
    m_archive.finalize();
}

void h2StreamConfigWidgetUiTest::rebuildWidget()
{
    m_widget.reset(new h2StreamConfigWidget());
    m_widget->resize(760, 780);
    m_widget->show();
}

/**
 * @test   h2StreamConfigWidgetUiTest::hintLabelRemoved
 * @brief  「双手32段骨骼模型。」这条提示文案已从界面上拿掉。
 * @details 目的：32 段不再是唯一格式，写死"32段"的提示会与新分组自相矛盾。
 *          设计思路：直接按 objectName 找旧标签，找不到才算通过——
 *          只断言"没有选中 32 段"是不够的，标签可能仍然留在界面上。
 * @expected 找不到 LBL_skeleton_hint
 * @priority P0
 */
void h2StreamConfigWidgetUiTest::hintLabelRemoved()
{
    QLabel* hintLabel = child<QLabel>(m_widget.data(), kRemovedHintLabelName);
    QVERIFY2(hintLabel == nullptr, "旧的 LBL_skeleton_hint 提示标签仍然存在");

    m_archive.capture(QStringLiteral("01-hint-label-removed"), m_widget.data());
}

/**
 * @test   h2StreamConfigWidgetUiTest::skeletonFormatDefaultsTo42WithoutConfig
 * @brief  没有配置文件时，「转发格式」页默认勾选 42 段。
 * @details 目的：当前只支持 42 段，界面必须跟着 SDK 默认值走，不能停在 .ui 里写死的旧选项。
 *          设计思路：本槽排在会改写流配置的用例之前，此时 SDK 里就是默认配置；
 *          先断言 SDK 字段，再断言界面勾选，并确认 32/OpenXR 按钮已被移除。
 * @expected SDK skeletonFormat == SkeletonFormat_42；只有 RB_skeleton42 存在且勾选
 * @priority P0
 */
void h2StreamConfigWidgetUiTest::skeletonFormatDefaultsTo42WithoutConfig()
{
    MotionGloveStreamConfig cfg;
    CoreSdk_getGloveStreamConfig(&cfg);
    QVERIFY2(cfg.skeletonFormat == SkeletonFormat_42,
             "没有配置文件时 SDK 的默认骨骼段数不是 42");

    QRadioButton* radio42 = child<QRadioButton>(m_widget.data(), kFormat42Name);
    QVERIFY2(radio42 != nullptr, "缺少 42 段单选按钮 RB_skeleton42");
    QVERIFY2(radio42->isChecked(), "没有配置文件时界面没有勾选 42 段");
    QVERIFY2(child<QRadioButton>(m_widget.data(), kRemovedFormat32Name) == nullptr,
             "32 段发送格式单选按钮没有从界面移除");
    QVERIFY2(child<QRadioButton>(m_widget.data(), kRemovedFormatOpenXRName) == nullptr,
             "OpenXR 发送格式单选按钮没有从界面移除");

    m_archive.capture(QStringLiteral("01b-default-format-42"), m_widget.data());
}

/**
 * @test   h2StreamConfigWidgetUiTest::skeletonFormatGroupHasOnly42Option
 * @brief  骨骼段数分组位于「位移」与「旋转」之间，且只保留 42 段一个选项。
 * @details 目的：32 / OpenXR 已从产品形态中移除，界面不能再给用户选择。
 *          设计思路：用布局索引断言分组位置，再按 objectName 确认旧按钮不存在。
 * @expected 分组存在、位置正确、只有 RB_skeleton42
 * @priority P0
 */
void h2StreamConfigWidgetUiTest::skeletonFormatGroupHasOnly42Option()
{
    QGroupBox* formatGroup = child<QGroupBox>(m_widget.data(), kFormatGroupName);
    QVERIFY2(formatGroup != nullptr, "缺少骨骼段数分组 GBX_skeletonFormat");

    QGroupBox* displacementGroup = child<QGroupBox>(m_widget.data(), kDisplacementGroupName);
    QGroupBox* rotationGroup = child<QGroupBox>(m_widget.data(), kRotationGroupName);
    QVERIFY2(displacementGroup != nullptr, "缺少位移分组 GBX_loc");
    QVERIFY2(rotationGroup != nullptr, "缺少旋转分组 GBX_rot");

    QWidget* container = formatGroup->parentWidget();
    QVERIFY2(container != nullptr, "骨骼段数分组没有父控件");
    QVERIFY2(displacementGroup->parentWidget() == container, "位移分组与骨骼段数分组不在同一容器");
    QVERIFY2(rotationGroup->parentWidget() == container, "旋转分组与骨骼段数分组不在同一容器");

    QLayout* layout = container->layout();
    QVERIFY2(layout != nullptr, "分组容器缺少布局");
    const int displacementIndex = layout->indexOf(displacementGroup);
    const int formatIndex = layout->indexOf(formatGroup);
    const int rotationIndex = layout->indexOf(rotationGroup);
    QCOMPARE(formatIndex, displacementIndex + 1);
    QCOMPARE(rotationIndex, displacementIndex + 2);

    QRadioButton* radio42 = child<QRadioButton>(m_widget.data(), kFormat42Name);
    QVERIFY2(radio42 != nullptr, "缺少 42 段单选按钮 RB_skeleton42");
    QVERIFY2(radio42->isChecked(), "唯一的骨骼段数选项未处于选中状态");
    QVERIFY2(child<QRadioButton>(m_widget.data(), kRemovedFormat32Name) == nullptr,
             "界面仍存在 32 段发送格式选项");
    QVERIFY2(child<QRadioButton>(m_widget.data(), kRemovedFormatOpenXRName) == nullptr,
             "界面仍存在 OpenXR 发送格式选项");

    m_archive.capture(QStringLiteral("02-format-group-only-42"), m_widget.data(), formatGroup);
}

/**
 * @test   h2StreamConfigWidgetUiTest::skeletonFormatReflectsConfig
 * @brief  打开界面时始终勾选 42 段，即使 SDK 中残留历史配置值。
 * @details 目的：SDK 已在读取配置时把 0/2 回落到 42；这里额外验证内存里被人为写入
 *          历史值的极端情况，界面也不能跟着切回已删除的格式。
 *          设计思路：直接把 skeletonFormat 强转成历史值 0 写进 SDK，重建控件后断言 42 仍选中。
 * @expected 只有 RB_skeleton42 被勾选
 * @priority P1
 */
void h2StreamConfigWidgetUiTest::skeletonFormatReflectsConfig()
{
    MotionGloveStreamConfig cfg;
    CoreSdk_getGloveStreamConfig(&cfg);
    cfg.skeletonFormat = static_cast<SkeletonFormat_TypeDef>(0);
    CoreSdk_setGloveStreamConfig(cfg);

    rebuildWidget();
    QVERIFY2(m_widget != nullptr, "无法按指定配置构造 h2StreamConfigWidget");
    QVERIFY(QTest::qWaitForWindowExposed(m_widget.data()));

    QRadioButton* radio42 = child<QRadioButton>(m_widget.data(), kFormat42Name);
    QVERIFY2(radio42 != nullptr, "缺少 42 段单选按钮 RB_skeleton42");
    QVERIFY2(radio42->isChecked(), "SDK 中残留历史格式值时界面没有勾选 42 段");

    m_archive.capture(QStringLiteral("03-format-reflects-config"), m_widget.data(), radio42);
}

/**
 * @test   h2StreamConfigWidgetUiTest::skeletonFormatWritesBack
 * @brief  writeH2StreamConfig() 把 skeletonFormat 固定写回 42 段。
 * @details 目的：设置对话框点「确定」时调用 writeH2StreamConfig()，
 *          漏掉 skeletonFormat 就会让界面选择永远落不到配置文件里。
 *          设计思路：先把 SDK 里的格式改成历史值 0，再点唯一选项并写回，读回应为 42。
 * @expected 读回的 skeletonFormat == SkeletonFormat_42
 * @priority P0
 */
void h2StreamConfigWidgetUiTest::skeletonFormatWritesBack()
{
    MotionGloveStreamConfig before;
    CoreSdk_getGloveStreamConfig(&before);
    before.skeletonFormat = static_cast<SkeletonFormat_TypeDef>(0);
    CoreSdk_setGloveStreamConfig(before);

    QRadioButton* radio42 = child<QRadioButton>(m_widget.data(), kFormat42Name);
    QVERIFY2(radio42 != nullptr, "缺少 42 段单选按钮 RB_skeleton42");
    // CarbonUI 样式的单选按钮被点击时若已选中会切成未选中，先确认状态再决定是否点击。
    if (!radio42->isChecked())
    {
        QTest::mouseClick(radio42, Qt::LeftButton);
    }
    QVERIFY2(radio42->isChecked(), "写回前 42 段单选按钮未处于选中状态");

    m_widget->writeH2StreamConfig();

    MotionGloveStreamConfig written;
    CoreSdk_getGloveStreamConfig(&written);
    QCOMPARE(static_cast<int>(written.skeletonFormat), static_cast<int>(SkeletonFormat_42));

    m_archive.capture(QStringLiteral("04-format-writes-back"), m_widget.data());
}
