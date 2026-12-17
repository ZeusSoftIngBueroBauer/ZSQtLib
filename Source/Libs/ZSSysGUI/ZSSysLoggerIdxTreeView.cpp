/*******************************************************************************

Copyright 2004 - 2023 by ZeusSoft, Ing. Buero Bauer
                         Gewerbepark 28
                         D-83670 Bad Heilbrunn
                         Tel: 0049 8046 9488
                         www.zeussoft.de
                         E-Mail: mailbox@zeussoft.de

--------------------------------------------------------------------------------

Content: This file is part of the ZSQtLib.

This file may be used with no license restrictions for your needs. But it is not
allowed to resell any modules of the ZSQtLib veiling the original developer of
the modules. Therefore the copyright link to ZeusSoft, Ing. Buero Bauer must not
be removed from the header of the source code modules.

ZeusSoft, Ing. Buero Bauer provides the source code as is without any guarantee
that the code is written without faults.

ZeusSoft, Ing. Buero Bauer does not assume any liability for any damages which
may result in using the software modules.

*******************************************************************************/

#include "ZSSysGUI/ZSSysLoggerIdxTreeView.h"
#include "ZSSysGUI/ZSSysLoggerIdxTreeModel.h"
#include "ZSSysGUI/ZSSysEditEnumValueDlg.h"
#include "ZSSysGUI/ZSSysEditStringValueDlg.h"
#include "ZSSysGUI/ZSSysGUIAux.h"
#include "ZSSys/ZSSysAux.h"
#include "ZSSys/ZSSysException.h"
#include "ZSSys/ZSSysLogger.h"
#include "ZSSys/ZSSysLoggerIdxTree.h"

#include <QtGui/qevent.h>
#include <QtWidgets/qapplication.h>
#include <QtWidgets/qcheckbox.h>
#include <QtWidgets/qcombobox.h>
#include <QtWidgets/qmenu.h>
#include <QtWidgets/qinputdialog.h>

#include "ZSSys/ZSSysMemLeakDump.h"

using namespace ZS::System;
using namespace ZS::System::GUI;


/*******************************************************************************
class CDelegateIdxTreeLoggers : public QStyledItemDelegate
*******************************************************************************/

/*==============================================================================
public: // ctors and dtor
==============================================================================*/

//------------------------------------------------------------------------------
CDelegateIdxTreeLoggers::CDelegateIdxTreeLoggers(QObject* i_pObjParent) :
//------------------------------------------------------------------------------
    QStyledItemDelegate(i_pObjParent),
    m_rectChkBoxEnabled(0, 0, 10, 10),
    m_rectChkBoxAddThreadName(0, 0, 10, 10),
    m_rectChkBoxAddDateTime(0, 0, 10, 10),
    m_rectChkBoxAddSystemTime(0, 0, 10, 10)
{
}

//------------------------------------------------------------------------------
CDelegateIdxTreeLoggers::~CDelegateIdxTreeLoggers()
//------------------------------------------------------------------------------
{
}

/*==============================================================================
public: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
bool CDelegateIdxTreeLoggers::isCheckBoxEnabledHit(
    const QRect& i_rectVisual,
    const QPoint& i_ptPos,
    const QModelIndex& i_modelIdx )
//------------------------------------------------------------------------------
{
    bool bIsHit = false;

    // If the check box is bigger than the visual rect ..
    if( i_rectVisual.width() <= m_rectChkBoxEnabled.width()
     && i_rectVisual.height() <= m_rectChkBoxEnabled.height() )
    {
        bIsHit = true;
    }
    // If the check box is smaller than the visual rect ..
    else
    {
        QRect rectCheckBox = m_rectChkBoxEnabled;

        rectCheckBox.moveLeft(i_rectVisual.left());
        rectCheckBox.moveTop(i_rectVisual.top());

        if( i_rectVisual.width() > m_rectChkBoxEnabled.width() )
        {
            rectCheckBox.moveLeft(i_rectVisual.left()+(i_rectVisual.width()-m_rectChkBoxEnabled.width())/2);
        }
        if( i_rectVisual.height() > m_rectChkBoxEnabled.height() )
        {
            rectCheckBox.moveTop(i_rectVisual.top()+(i_rectVisual.height()-m_rectChkBoxEnabled.height())/2);
        }
        if( rectCheckBox.contains(i_ptPos) )
        {
            bIsHit = true;
        }
    }
    return bIsHit;
}

//------------------------------------------------------------------------------
bool CDelegateIdxTreeLoggers::isCheckBoxAddThreadNameHit(
    const QRect& i_rectVisual,
    const QPoint& i_ptPos,
    const QModelIndex& i_modelIdx )
//------------------------------------------------------------------------------
{
    bool bIsHit = false;

    // If the check box is bigger than the visual rect ..
    if( i_rectVisual.width() <= m_rectChkBoxAddThreadName.width()
     && i_rectVisual.height() <= m_rectChkBoxAddThreadName.height() )
    {
        bIsHit = true;
    }
    // If the check box is smaller than the visual rect ..
    else
    {
        QRect rectCheckBox = m_rectChkBoxAddThreadName;

        rectCheckBox.moveLeft(i_rectVisual.left());
        rectCheckBox.moveTop(i_rectVisual.top());

        if( i_rectVisual.width() > m_rectChkBoxAddThreadName.width() )
        {
            rectCheckBox.moveLeft(i_rectVisual.left()+(i_rectVisual.width()-m_rectChkBoxAddThreadName.width())/2);
        }
        if( i_rectVisual.height() > m_rectChkBoxAddThreadName.height() )
        {
            rectCheckBox.moveTop(i_rectVisual.top()+(i_rectVisual.height()-m_rectChkBoxAddThreadName.height())/2);
        }
        if( rectCheckBox.contains(i_ptPos) )
        {
            bIsHit = true;
        }
    }
    return bIsHit;
}

//------------------------------------------------------------------------------
bool CDelegateIdxTreeLoggers::isCheckBoxAddDateTimeHit(
    const QRect& i_rectVisual,
    const QPoint& i_ptPos,
    const QModelIndex& i_modelIdx )
//------------------------------------------------------------------------------
{
    bool bIsHit = false;

    // If the check box is bigger than the visual rect ..
    if( i_rectVisual.width() <= m_rectChkBoxAddDateTime.width()
     && i_rectVisual.height() <= m_rectChkBoxAddDateTime.height() )
    {
        bIsHit = true;
    }
    // If the check box is smaller than the visual rect ..
    else
    {
        QRect rectCheckBox = m_rectChkBoxAddDateTime;

        rectCheckBox.moveLeft(i_rectVisual.left());
        rectCheckBox.moveTop(i_rectVisual.top());

        if( i_rectVisual.width() > m_rectChkBoxAddDateTime.width() )
        {
            rectCheckBox.moveLeft(i_rectVisual.left()+(i_rectVisual.width()-m_rectChkBoxAddDateTime.width())/2);
        }
        if( i_rectVisual.height() > m_rectChkBoxAddDateTime.height() )
        {
            rectCheckBox.moveTop(i_rectVisual.top()+(i_rectVisual.height()-m_rectChkBoxAddDateTime.height())/2);
        }
        if( rectCheckBox.contains(i_ptPos) )
        {
            bIsHit = true;
        }
    }
    return bIsHit;
}

//------------------------------------------------------------------------------
bool CDelegateIdxTreeLoggers::isCheckBoxAddSystemTimeHit(
    const QRect& i_rectVisual,
    const QPoint& i_ptPos,
    const QModelIndex& i_modelIdx )
//------------------------------------------------------------------------------
{
    bool bIsHit = false;

    // If the check box is bigger than the visual rect ..
    if( i_rectVisual.width() <= m_rectChkBoxAddSystemTime.width()
     && i_rectVisual.height() <= m_rectChkBoxAddSystemTime.height() )
    {
        bIsHit = true;
    }
    // If the check box is smaller than the visual rect ..
    else
    {
        QRect rectCheckBox = m_rectChkBoxAddSystemTime;

        rectCheckBox.moveLeft(i_rectVisual.left());
        rectCheckBox.moveTop(i_rectVisual.top());

        if( i_rectVisual.width() > m_rectChkBoxAddSystemTime.width() )
        {
            rectCheckBox.moveLeft(i_rectVisual.left()+(i_rectVisual.width()-m_rectChkBoxAddSystemTime.width())/2);
        }
        if( i_rectVisual.height() > m_rectChkBoxAddSystemTime.height() )
        {
            rectCheckBox.moveTop(i_rectVisual.top()+(i_rectVisual.height()-m_rectChkBoxAddSystemTime.height())/2);
        }
        if( rectCheckBox.contains(i_ptPos) )
        {
            bIsHit = true;
        }
    }
    return bIsHit;
}

/*==============================================================================
public: // overridables of base class QItemDelegate
==============================================================================*/

//------------------------------------------------------------------------------
void CDelegateIdxTreeLoggers::paint(
    QPainter* i_pPainter,
    const QStyleOptionViewItem& i_styleOption,
    const QModelIndex& i_modelIdx ) const
//------------------------------------------------------------------------------
{
    bool bHandled = false;

    if (i_modelIdx.isValid()) {
        const CIdxTreeEntry* pTreeEntry = static_cast<const CIdxTreeEntry*>(i_modelIdx.internalPointer());
        QStyleOptionViewItem styleOption  = i_styleOption;
        switch (i_modelIdx.column())
        {
            case CModelIdxTreeLoggers::EColumnEnabled:
            case CModelIdxTreeLoggers::EColumnAddThreadName:
            case CModelIdxTreeLoggers::EColumnAddDateTime:
            case CModelIdxTreeLoggers::EColumnAddSystemTime:
            {
                if (pTreeEntry->isLeave()) {
                    bool bVal = i_modelIdx.model()->data(i_modelIdx, Qt::DisplayRole).toBool();
                    QStyleOptionButton styleOption;
                    QRect rctEditor = QApplication::style()->subElementRect(QStyle::SE_CheckBoxIndicator, &styleOption);
                    styleOption.rect = i_styleOption.rect;
                    styleOption.rect.setLeft(i_styleOption.rect.x() + i_styleOption.rect.width()/2 - rctEditor.width()/2);
                    if (bVal) {
                        styleOption.state = QStyle::State_On|QStyle::State_Enabled;
                    }
                    else {
                        styleOption.state = QStyle::State_Off|QStyle::State_Enabled;
                    }
                    QApplication::style()->drawControl(QStyle::CE_CheckBox, &styleOption, i_pPainter);
                    bHandled = true;
                }
                break;
            }
            default:
            {
                break;
            }
        }
    }
    if (!bHandled)
    {
        QStyledItemDelegate::paint(i_pPainter, i_styleOption, i_modelIdx);
    }
}

//------------------------------------------------------------------------------
QWidget* CDelegateIdxTreeLoggers::createEditor(
    QWidget* i_pWdgtParent,
    const QStyleOptionViewItem& i_styleOption,
    const QModelIndex& i_modelIdx ) const
//------------------------------------------------------------------------------
{
    QWidget* pWdgtEditor = nullptr;
    if (i_modelIdx.isValid()) {
        const CIdxTreeEntry* pTreeEntry = static_cast<const CIdxTreeEntry*>(i_modelIdx.internalPointer());

        switch (i_modelIdx.column())
        {
            case CModelIdxTreeLoggers::EColumnEnabled:
            case CModelIdxTreeLoggers::EColumnAddThreadName:
            case CModelIdxTreeLoggers::EColumnAddDateTime:
            case CModelIdxTreeLoggers::EColumnAddSystemTime:
            {
                if (pTreeEntry->isLeave()) {
                    // Dont't create an editor for the enabled check box. Otherwise the user
                    // would need to click twice on the cell in order to toggle the value.
                    // Changing the enabled value is realized by the TreeViewWidget's method
                    // "mouseReleaseEvent" if the enabled check box has been hit.
                    // pWdgtEditor = new QCheckBox(i_pWdgtParent);
                }
                break;
            }
            case CModelIdxTreeLoggers::EColumnLogLevel:
            {
                if (pTreeEntry->isLeave()) {
                    QComboBox* pCmb = new QComboBox(i_pWdgtParent);
                    pCmb->setObjectName(pTreeEntry->keyInTree() + ".LogLevel");
                    pWdgtEditor = pCmb;
                    CEnumLogDetailLevel eDetailLevel;
                    for (eDetailLevel = 0; eDetailLevel < CEnumLogDetailLevel::count(); ++eDetailLevel) {
                        pCmb->addItem(eDetailLevel.toString());
                    }
                    QObject::connect(
                        pCmb, QOverload<int>::of(&QComboBox::activated),
                        this, &CDelegateIdxTreeLoggers::onComboDetailLevelActivated);
                }
                break;
            }
            case CModelIdxTreeLoggers::EColumnDataFilter:
            {
                if (pTreeEntry->isLeave()) {
                    QLineEdit* pEdt = new QLineEdit(i_pWdgtParent);
                    pEdt->setObjectName(pTreeEntry->keyInTree() + ".DataFilter");
                    pWdgtEditor = pEdt;
                    QObject::connect(
                        pEdt, &QLineEdit::editingFinished,
                        this, &CDelegateIdxTreeLoggers::onEdtDataFilterEditingFinished);
                }
                break;
            }
            default:
            {
                break;
            }
        }
    }
    return pWdgtEditor;
}

//------------------------------------------------------------------------------
void CDelegateIdxTreeLoggers::setEditorData(
    QWidget* i_pWdgtEditor, const QModelIndex& i_modelIdx ) const
//------------------------------------------------------------------------------
{
    bool bHandled = false;
    if (i_modelIdx.isValid()) {
        const CIdxTreeEntry* pTreeEntry = static_cast<const CIdxTreeEntry*>(i_modelIdx.internalPointer());
        switch (i_modelIdx.column())
        {
            case CModelIdxTreeLoggers::EColumnEnabled:
            case CModelIdxTreeLoggers::EColumnAddThreadName:
            case CModelIdxTreeLoggers::EColumnAddDateTime:
            case CModelIdxTreeLoggers::EColumnAddSystemTime:
            {
                if (pTreeEntry->isLeave()) {
                    // No editor is used for the enabled check box. Otherwise the user
                    // would need to click twice on the cell in order to toggle the value.
                    // Changing the enabled value is realized by the TreeViewWidget's method
                    // "mouseReleaseEvent" if the enabled check box has been hit.
                }
                break;
            }
            case CModelIdxTreeLoggers::EColumnLogLevel:
            {
                if (pTreeEntry->isLeave()) {
                    QComboBox* pWdgtEditor = dynamic_cast<QComboBox*>(i_pWdgtEditor);
                    if (pWdgtEditor != nullptr) {
                        QString strVal = i_modelIdx.data(Qt::EditRole).toString();
                        int idx = pWdgtEditor->findText(strVal);
                        if (idx >= 0) {
                            pWdgtEditor->setCurrentIndex(idx);
                        }
                        pWdgtEditor->showPopup();
                        bHandled = true;
                    }
                }
                break;
            }
            case CModelIdxTreeLoggers::EColumnDataFilter:
            {
                if (pTreeEntry->isLeave()) {
                    QLineEdit* pWdgtEditor = dynamic_cast<QLineEdit*>(i_pWdgtEditor);
                    if (pWdgtEditor != nullptr) {
                        QString strVal = i_modelIdx.data(Qt::EditRole).toString();
                        pWdgtEditor->setText(strVal);
                        bHandled = true;
                    }
                }
                break;
            }
            default:
            {
                break;
            }
        }
    }
    if (!bHandled) {
        QStyledItemDelegate::setEditorData(i_pWdgtEditor, i_modelIdx);
    }
}

//------------------------------------------------------------------------------
void CDelegateIdxTreeLoggers::setModelData(
    QWidget* i_pWdgtEditor,
    QAbstractItemModel* i_pModel,
    const QModelIndex& i_modelIdx ) const
//------------------------------------------------------------------------------
{
    bool bHandled = false;

    if (i_modelIdx.isValid()) {
        const CIdxTreeEntry* pTreeEntry = static_cast<const CIdxTreeEntry*>(i_modelIdx.internalPointer());
        switch (i_modelIdx.column())
        {
            case CModelIdxTreeLoggers::EColumnEnabled:
            case CModelIdxTreeLoggers::EColumnAddThreadName:
            case CModelIdxTreeLoggers::EColumnAddDateTime:
            case CModelIdxTreeLoggers::EColumnAddSystemTime:
            {
                if (pTreeEntry->isLeave()) {
                    // No editor is used for the enabled check box. Otherwise the user
                    // would need to click twice on the cell in order to toggle the value.
                    // Changing the enabled value is realized by the TreeViewWidget's method
                    // "mouseReleaseEvent" if the enabled check box has been hit.
                }
                break;
            }
            case CModelIdxTreeLoggers::EColumnLogLevel:
            {
                if (pTreeEntry->isLeave()) {
                    QComboBox* pWdgtEditor = dynamic_cast<QComboBox*>(i_pWdgtEditor);
                    if (pWdgtEditor != nullptr) {
                        i_pModel->setData(i_modelIdx, pWdgtEditor->currentText(), Qt::EditRole);
                        bHandled = true;
                    }
                }
                break;
            }
            case CModelIdxTreeLoggers::EColumnDataFilter:
            {
                if (pTreeEntry->isLeave()) {
                    QLineEdit* pWdgtEditor = dynamic_cast<QLineEdit*>(i_pWdgtEditor);
                    if (pWdgtEditor != nullptr) {
                        i_pModel->setData(i_modelIdx, pWdgtEditor->text(), Qt::EditRole);
                        bHandled = true;
                    }
                }
                break;
            }
            default:
            {
                break;
            }
        }
    }
    if (!bHandled) {
        QStyledItemDelegate::setModelData(i_pWdgtEditor, i_pModel, i_modelIdx);
    }
}

//------------------------------------------------------------------------------
void CDelegateIdxTreeLoggers::updateEditorGeometry(
    QWidget* i_pWdgtEditor,
    const QStyleOptionViewItem& i_styleOption,
    const QModelIndex& i_modelIdx ) const
//------------------------------------------------------------------------------
{
    bool bHandled = false;

    if (i_modelIdx.isValid()) {
        const CIdxTreeEntry* pTreeEntry = static_cast<const CIdxTreeEntry*>(i_modelIdx.internalPointer());
        switch (i_modelIdx.column())
        {
            case CModelIdxTreeLoggers::EColumnEnabled:
            case CModelIdxTreeLoggers::EColumnAddThreadName:
            case CModelIdxTreeLoggers::EColumnAddDateTime:
            case CModelIdxTreeLoggers::EColumnAddSystemTime:
            {
                if (pTreeEntry->isLeave()) {
                    // No editor is used for the enabled check box. Otherwise the user
                    // would need to click twice on the cell in order to toggle the value.
                    // Changing the enabled value is realized by the TreeViewWidget's method
                    // "mouseReleaseEvent" if the enabled check box has been hit.
                }
                break;
            }
            default:
            {
                break;
            }
        }
    }
    if (!bHandled) {
        QStyledItemDelegate::updateEditorGeometry(i_pWdgtEditor, i_styleOption, i_modelIdx);
    }
}

/*==============================================================================
protected slots:
==============================================================================*/

//------------------------------------------------------------------------------
void CDelegateIdxTreeLoggers::onComboDetailLevelActivated( int i_idx )
//------------------------------------------------------------------------------
{
    QComboBox* pCmb = dynamic_cast<QComboBox*>(sender());
    if (pCmb != nullptr) {
        emit commitData(pCmb);
        emit closeEditor(pCmb);
    }
}

//------------------------------------------------------------------------------
void CDelegateIdxTreeLoggers::onEdtDataFilterEditingFinished()
//------------------------------------------------------------------------------
{
}


/*******************************************************************************
class CTreeViewIdxTreeLoggers : public QTreeView
*******************************************************************************/

/*==============================================================================
public: // ctors and dtor
==============================================================================*/

//------------------------------------------------------------------------------
CTreeViewIdxTreeLoggers::CTreeViewIdxTreeLoggers(
    CModelIdxTreeLoggers* i_pModel, QWidget* i_pWdgtParent ) :
//------------------------------------------------------------------------------
    QTreeView(i_pWdgtParent)
{
    setModel(i_pModel);

    m_pDelegate = new CDelegateIdxTreeLoggers(this);

    setSelectionBehavior(QAbstractItemView::SelectItems);
    setSelectionMode(QAbstractItemView::SingleSelection);
    setAlternatingRowColors(true);
    setAllColumnsShowFocus(true);
    setEditTriggers(QAbstractItemView::AllEditTriggers);

    //hideColumn(CIdxTreeModel::EColumnTreeEntryName);
    hideColumn(CIdxTreeModel::EColumnInternalId);
    hideColumn(CIdxTreeModel::EColumnTreeEntryType);
    //hideColumn(CIdxTreeModel::EColumnIdxInTree);
    hideColumn(CIdxTreeModel::EColumnIdxInParentBranch);
    hideColumn(CIdxTreeModel::EColumnKeyInTree);
    hideColumn(CIdxTreeModel::EColumnKeyInParentBranch);
    //hideColumn(CModelIdxTreeLoggers::EColumnEnabled);
    //hideColumn(CModelIdxTreeLoggers::EColumnDetailLevel);
    //hideColumn(CModelIdxTreeLoggers::EColumnDataFilter);
    //hideColumn(CModelIdxTreeLoggers::EColumnNameSpace);
    //hideColumn(CModelIdxTreeLoggers::EColumnClassName);
    //hideColumn(CModelIdxTreeLoggers::EColumnObjName);
    hideColumn(CModelIdxTreeLoggers::EColumnObjAddress);

    setItemDelegate(m_pDelegate);

    // Context Popup Menu of Name Space Branches
    //------------------------------------------

    m_pMenuNameSpaceContext = new QMenu("Name Space", this);

    m_pActionNameSpaceTitle = new QAction("Name Space:", this);

    QPixmap pxmExpandAll(":/ZS/TreeView/TreeViewExpandAll.png");
    m_pActionNameSpaceExpand = new QAction(pxmExpandAll, "Expand", this);
    m_pMenuNameSpaceContext->addAction(m_pActionNameSpaceExpand);

    QObject::connect(
        m_pActionNameSpaceExpand, &QAction::triggered,
        this, &CTreeViewIdxTreeLoggers::onActionNameSpaceExpandTriggered);

    QPixmap pxmCollapseAll(":/ZS/TreeView/TreeViewCollapseAll.png");
    m_pActionNameSpaceCollapse = new QAction(pxmCollapseAll, "Collapse", this);
    m_pMenuNameSpaceContext->addAction(m_pActionNameSpaceCollapse);

    QObject::connect(
        m_pActionNameSpaceCollapse, &QAction::triggered,
        this, &CTreeViewIdxTreeLoggers::onActionNameSpaceCollapseTriggered);

    m_pMenuNameSpaceContext->addSeparator();

    QFont fntActionTitle = m_pActionNameSpaceTitle->font();
    fntActionTitle.setBold(true);
    m_pActionNameSpaceTitle->setFont(fntActionTitle);
    m_pMenuNameSpaceContext->addAction(m_pActionNameSpaceTitle);

    m_pActionNameSpaceEnableLoggers = new QAction("Recursively Enable Loggers",this);
    m_pMenuNameSpaceContext->addAction(m_pActionNameSpaceEnableLoggers);

    QObject::connect(
        m_pActionNameSpaceEnableLoggers, &QAction::triggered,
        this, &CTreeViewIdxTreeLoggers::onActionNameSpaceEnableLoggersTriggered);

    m_pActionNameSpaceDisableLoggers = new QAction("Recursively Disable Loggers",this);
    m_pMenuNameSpaceContext->addAction(m_pActionNameSpaceDisableLoggers);

    QObject::connect(
        m_pActionNameSpaceDisableLoggers, &QAction::triggered,
        this, &CTreeViewIdxTreeLoggers::onActionNameSpaceDisableLoggersTriggered);

    m_pMenuNameSpaceContext->addSeparator();

    m_pActionNameSpaceSetLoggersDetailLevel = new QAction("Recursively Set Detail Level of Loggers",this);
    m_pMenuNameSpaceContext->addAction(m_pActionNameSpaceSetLoggersDetailLevel);

    QObject::connect(
        m_pActionNameSpaceSetLoggersDetailLevel, &QAction::triggered,
        this, &CTreeViewIdxTreeLoggers::onActionNameSpaceSetLoggersDetailLevelTriggered);

    m_pActionNameSpaceSetLoggersDataFilter = new QAction("Recursively Set Data Filter of Loggers",this);
    m_pMenuNameSpaceContext->addAction(m_pActionNameSpaceSetLoggersDataFilter);

    QObject::connect(
        m_pActionNameSpaceSetLoggersDataFilter, &QAction::triggered,
        this, &CTreeViewIdxTreeLoggers::onActionNameSpaceSetLoggersDataFilterTriggered);
}

//------------------------------------------------------------------------------
CTreeViewIdxTreeLoggers::~CTreeViewIdxTreeLoggers()
//------------------------------------------------------------------------------
{
}

/*==============================================================================
public: // overridable slots of base class QTreeView
==============================================================================*/

//------------------------------------------------------------------------------
void CTreeViewIdxTreeLoggers::expandAll()
//------------------------------------------------------------------------------
{
    QTreeView::expandAll();
    QModelIndex modelIdxRoot = model()->index(0, 0, QModelIndex());
    expandRecursive(modelIdxRoot);
}

//------------------------------------------------------------------------------
void CTreeViewIdxTreeLoggers::collapseAll()
//------------------------------------------------------------------------------
{
    QTreeView::collapseAll();
    QModelIndex modelIdxRoot = model()->index(0, 0, QModelIndex());
    collapseRecursive(modelIdxRoot);
}

/*==============================================================================
public: // overridables
==============================================================================*/

//------------------------------------------------------------------------------
void CTreeViewIdxTreeLoggers::expandRecursive( const QModelIndex& i_modelIdx )
//------------------------------------------------------------------------------
{
    CIdxTreeEntry* pTreeEntry = static_cast<CIdxTreeEntry*>(i_modelIdx.internalPointer());
    if (pTreeEntry != nullptr) {
        if (pTreeEntry->isRoot() || pTreeEntry->isBranch()) {
            for (int idxEntry = 0; idxEntry < pTreeEntry->count(); ++idxEntry) {
                CIdxTreeEntry* pTreeEntryChild = pTreeEntry->at(idxEntry);
                if (pTreeEntryChild->isBranch()) {
                    QModelIndex modelIdxChild = model()->index(idxEntry, 0, i_modelIdx);
                    expandRecursive(modelIdxChild);
                }
            }
            expand(i_modelIdx);
        }
    }
}

//------------------------------------------------------------------------------
void CTreeViewIdxTreeLoggers::collapseRecursive( const QModelIndex& i_modelIdx )
//------------------------------------------------------------------------------
{
    CIdxTreeEntry* pTreeEntry = static_cast<CIdxTreeEntry*>(i_modelIdx.internalPointer());
    if (pTreeEntry != nullptr) {
        if (pTreeEntry->isRoot() || pTreeEntry->isBranch()) {
            for (int idxEntry = 0; idxEntry < pTreeEntry->count(); ++idxEntry) {
                CIdxTreeEntry* pTreeEntryChild = pTreeEntry->at(idxEntry);
                if (pTreeEntry->isBranch()) {
                    QModelIndex modelIdx = model()->index(idxEntry, 0, i_modelIdx);
                    collapseRecursive(modelIdx);
                }
            }
            collapse(i_modelIdx);
        }
    }
}

/*==============================================================================
public: // slots (hiding not overridable slots with same name in QTreeView)
==============================================================================*/

//------------------------------------------------------------------------------
void CTreeViewIdxTreeLoggers::expand( const QModelIndex& i_modelIdx )
//------------------------------------------------------------------------------
{
    // If calling "expandAll" the signal "expanded" is not invoked for all
    // nodes of the tree view. This is a workaround to store the "expanded"
    // state of the model tree node in order to restore this state on changing
    // the sort order of the model.
    QTreeView::expand(i_modelIdx);
    if (i_modelIdx.isValid()) {
        onExpanded(i_modelIdx);
    }
}

//------------------------------------------------------------------------------
void CTreeViewIdxTreeLoggers::collapse( const QModelIndex& i_modelIdx )
//------------------------------------------------------------------------------
{
    // If calling "collapseAll" the signal "collapsed" is not invoked for all
    // nodes of the tree view. This is a workaround to store the "expanded"
    // state of the model tree node in order to restore this state on changing
    // the sort order of the model.
    QTreeView::collapse(i_modelIdx);
    if (i_modelIdx.isValid()) {
        onCollapsed(i_modelIdx);
    }
}

/*==============================================================================
protected slots:
==============================================================================*/

//------------------------------------------------------------------------------
void CTreeViewIdxTreeLoggers::onCollapsed( const QModelIndex& i_modelIdx )
//------------------------------------------------------------------------------
{
    if (i_modelIdx.isValid()) {
        CIdxTreeModel* pModelIdxTree = dynamic_cast<CIdxTreeModel*>(model());
        CIdxTreeEntry* pTreeEntry = static_cast<CIdxTreeEntry*>(i_modelIdx.internalPointer());
        if (pTreeEntry->isRoot() || pTreeEntry->isBranch()) {
            //pModelIdxTree->setIsExpanded(pTreeEntry, false);
        }
    }
}

//------------------------------------------------------------------------------
void CTreeViewIdxTreeLoggers::onExpanded( const QModelIndex& i_modelIdx )
//------------------------------------------------------------------------------
{
    if (i_modelIdx.isValid()) {
        #if QT_VERSION >= 0x040000 && QT_VERSION < QT_VERSION_CHECK(5, 0, 0)
        //resizeColumnToContents(i_modelIdx.column());
        #elif QT_VERSION >= QT_VERSION_CHECK(5, 0, 0) && QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
        // Cannot invoke resizeColumnToContents as this leads to an exception.
        #endif

        CIdxTreeModel* pModelIdxTree = dynamic_cast<CIdxTreeModel*>(model());
        CIdxTreeEntry* pTreeEntry = static_cast<CIdxTreeEntry*>(i_modelIdx.internalPointer());
        if (pTreeEntry->isRoot() || pTreeEntry->isBranch()) {
            //pModelIdxTree->setIsExpanded(pTreeEntry, true);
        }
    }
}

/*==============================================================================
protected: // overridables of base class QTreeView
==============================================================================*/

//------------------------------------------------------------------------------
void CTreeViewIdxTreeLoggers::keyPressEvent( QKeyEvent* i_pEv )
//------------------------------------------------------------------------------
{
    bool bEventHandled = false;

    if( i_pEv->key() == Qt::Key_Return
     || i_pEv->key() == Qt::Key_Enter
     || i_pEv->key() == Qt::Key_Space
     || i_pEv->key() == Qt::Key_F5 )
    {
        QModelIndex modelIdxSelected = selectionModel()->currentIndex();
        if (modelIdxSelected.isValid()) {
            QAbstractItemModel* pModelAbstract = const_cast<QAbstractItemModel*>(modelIdxSelected.model());
            if (pModelAbstract != nullptr) {
                if (i_pEv->key() == Qt::Key_F5) {
                    //pModelAbstract->beginReset();
                    //pModelAbstract->endReset();
                }
                else {
                    CIdxTreeEntry* pTreeEntry = static_cast<CIdxTreeEntry*>(m_modelIdxSelectedOnMousePressEvent.internalPointer());
                    if (pTreeEntry->isLeave()) {
                        if (modelIdxSelected.column() == CModelIdxTreeLoggers::EColumnEnabled) {
                            QVariant val = pModelAbstract->data(modelIdxSelected, Qt::DisplayRole);
                            #if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
                            if (val.canConvert(QVariant::Bool)) {
                            #else
                            // static_cast to avoid deprecation warning
                            if (val.canConvert(static_cast<QMetaType>(QMetaType::Bool))) {
                            #endif
                                pModelAbstract->setData(modelIdxSelected, !val.toBool(), Qt::EditRole);
                            }
                            bEventHandled = true;
                        }
                    }
                }
            }
        }
    }
    if (!bEventHandled) {
        QTreeView::keyPressEvent(i_pEv);
    }
}

//------------------------------------------------------------------------------
void CTreeViewIdxTreeLoggers::mousePressEvent( QMouseEvent* i_pEv )
//------------------------------------------------------------------------------
{
    bool bEventHandled = false;
    m_modelIdxSelectedOnMousePressEvent = indexAt(i_pEv->pos());
    if (m_modelIdxSelectedOnMousePressEvent.isValid()) {
        CIdxTreeEntry* pTreeEntry = static_cast<CIdxTreeEntry*>(m_modelIdxSelectedOnMousePressEvent.internalPointer());
        if (pTreeEntry != nullptr) {
            if (i_pEv->buttons() & Qt::RightButton) {
                if (pTreeEntry->isRoot() || pTreeEntry->isBranch()) {
                    if (m_modelIdxSelectedOnMousePressEvent.column() == CIdxTreeModel::EColumnTreeEntryName) {
                        if (m_pMenuNameSpaceContext != nullptr) {
                            m_pActionNameSpaceTitle->setText( "Name Space: " + pTreeEntry->name() );
                            m_pMenuNameSpaceContext->popup(QWidget::mapToGlobal(i_pEv->pos()));
                        }
                        bEventHandled = true;
                    }
                }
            }
        }
    }
    if (!bEventHandled) {
        QTreeView::mousePressEvent(i_pEv);
    }
}

//------------------------------------------------------------------------------
void CTreeViewIdxTreeLoggers::mouseReleaseEvent( QMouseEvent* i_pEv )
//------------------------------------------------------------------------------
{
    bool bEventHandled = false;
    m_modelIdxSelectedOnMouseReleaseEvent = indexAt(i_pEv->pos());
    if (m_modelIdxSelectedOnMouseReleaseEvent.isValid()) {
        CIdxTreeEntry* pTreeEntry = static_cast<CIdxTreeEntry*>(m_modelIdxSelectedOnMouseReleaseEvent.internalPointer());
        if (pTreeEntry != nullptr && pTreeEntry->isLeave()) {
            QAbstractItemModel* pModelAbstract = const_cast<QAbstractItemModel*>(m_modelIdxSelectedOnMouseReleaseEvent.model());
            CDelegateIdxTreeLoggers* pDelegate = dynamic_cast<CDelegateIdxTreeLoggers*>(itemDelegate());
            QRect rectVisual = visualRect(m_modelIdxSelectedOnMouseReleaseEvent);
            switch (m_modelIdxSelectedOnMouseReleaseEvent.column()) {
                case CModelIdxTreeLoggers::EColumnEnabled: {
                    if (pDelegate != nullptr && pDelegate->isCheckBoxEnabledHit(rectVisual,i_pEv->pos(),m_modelIdxSelectedOnMouseReleaseEvent)) {
                        QVariant val = pModelAbstract->data(m_modelIdxSelectedOnMouseReleaseEvent, Qt::DisplayRole);
                        #if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
                        if (val.canConvert(QVariant::Bool)) {
                        #else
                        // static_cast to avoid deprecation warning
                        if (val.canConvert(static_cast<QMetaType>(QMetaType::Bool))) {
                        #endif
                            pModelAbstract->setData(m_modelIdxSelectedOnMouseReleaseEvent, !val.toBool(), Qt::EditRole);
                        }
                        bEventHandled = true;
                    }
                    break;
                }
                case CModelIdxTreeLoggers::EColumnAddThreadName: {
                    if (pDelegate != nullptr && pDelegate->isCheckBoxAddThreadNameHit(rectVisual,i_pEv->pos(),m_modelIdxSelectedOnMouseReleaseEvent)) {
                        QVariant val = pModelAbstract->data(m_modelIdxSelectedOnMouseReleaseEvent, Qt::DisplayRole);
                        #if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
                        if (val.canConvert(QVariant::Bool)) {
                        #else
                        // static_cast to avoid deprecation warning
                        if (val.canConvert(static_cast<QMetaType>(QMetaType::Bool))) {
                        #endif
                            pModelAbstract->setData(m_modelIdxSelectedOnMouseReleaseEvent, !val.toBool(), Qt::EditRole);
                        }
                        bEventHandled = true;
                    }
                    break;
                }
                case CModelIdxTreeLoggers::EColumnAddDateTime: {
                    if (pDelegate != nullptr && pDelegate->isCheckBoxAddDateTimeHit(rectVisual,i_pEv->pos(),m_modelIdxSelectedOnMouseReleaseEvent)) {
                        QVariant val = pModelAbstract->data(m_modelIdxSelectedOnMouseReleaseEvent, Qt::DisplayRole);
                        #if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
                        if (val.canConvert(QVariant::Bool)) {
                        #else
                        // static_cast to avoid deprecation warning
                        if (val.canConvert(static_cast<QMetaType>(QMetaType::Bool))) {
                        #endif
                            pModelAbstract->setData(m_modelIdxSelectedOnMouseReleaseEvent, !val.toBool(), Qt::EditRole);
                        }
                        bEventHandled = true;
                    }
                    break;
                }
                case CModelIdxTreeLoggers::EColumnAddSystemTime: {
                    if (pDelegate != nullptr && pDelegate->isCheckBoxAddSystemTimeHit(rectVisual,i_pEv->pos(),m_modelIdxSelectedOnMouseReleaseEvent)) {
                        QVariant val = pModelAbstract->data(m_modelIdxSelectedOnMouseReleaseEvent, Qt::DisplayRole);
                        #if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
                        if (val.canConvert(QVariant::Bool)) {
                        #else
                        // static_cast to avoid deprecation warning
                        if (val.canConvert(static_cast<QMetaType>(QMetaType::Bool))) {
                        #endif
                            pModelAbstract->setData(m_modelIdxSelectedOnMouseReleaseEvent, !val.toBool(), Qt::EditRole);
                        }
                        bEventHandled = true;
                    }
                    break;
                }
                default: {
                    break;
                }
            }
        }
    }
    if (!bEventHandled) {
        QTreeView::mouseReleaseEvent(i_pEv);
    }
}

/*==============================================================================
protected slots:
==============================================================================*/

//------------------------------------------------------------------------------
void CTreeViewIdxTreeLoggers::onActionNameSpaceExpandTriggered( bool i_bChecked )
//------------------------------------------------------------------------------
{
    if (m_modelIdxSelectedOnMousePressEvent.isValid()) {
        expandRecursive(m_modelIdxSelectedOnMousePressEvent);
        for (int idxClm = 0; idxClm < CIdxTreeModel::EColumnCount; idxClm++) {
            resizeColumnToContents(idxClm);
        }
    }
}

//------------------------------------------------------------------------------
void CTreeViewIdxTreeLoggers::onActionNameSpaceCollapseTriggered( bool i_bChecked )
//------------------------------------------------------------------------------
{
    if (m_modelIdxSelectedOnMousePressEvent.isValid()) {
        collapseRecursive(m_modelIdxSelectedOnMousePressEvent);
    }
}

//------------------------------------------------------------------------------
void CTreeViewIdxTreeLoggers::onActionNameSpaceEnableLoggersTriggered( bool i_bChecked )
//------------------------------------------------------------------------------
{
    if (m_modelIdxSelectedOnMousePressEvent.isValid()) {
        CModelIdxTreeLoggers* pModelIdxTree = dynamic_cast<CModelIdxTreeLoggers*>(model());
        CIdxTreeEntry* pTreeEntry = static_cast<CIdxTreeEntry*>(m_modelIdxSelectedOnMouseReleaseEvent.internalPointer());
        if (pModelIdxTree != nullptr && pTreeEntry != nullptr) {
            pModelIdxTree->setEnabled(pTreeEntry, EEnabled::Yes);
        }
    }
}

//------------------------------------------------------------------------------
void CTreeViewIdxTreeLoggers::onActionNameSpaceDisableLoggersTriggered( bool i_bChecked )
//------------------------------------------------------------------------------
{
    if (m_modelIdxSelectedOnMousePressEvent.isValid()) {
        CModelIdxTreeLoggers* pModelIdxTree = dynamic_cast<CModelIdxTreeLoggers*>(model());
        CIdxTreeEntry* pTreeEntry = static_cast<CIdxTreeEntry*>(m_modelIdxSelectedOnMouseReleaseEvent.internalPointer());
        if (pModelIdxTree != nullptr && pTreeEntry != nullptr) {
            pModelIdxTree->setEnabled(pTreeEntry, EEnabled::No);
        }
    }
}

//------------------------------------------------------------------------------
void CTreeViewIdxTreeLoggers::onActionNameSpaceSetLoggersDetailLevelTriggered( bool i_bChecked )
//------------------------------------------------------------------------------
{
    if (m_modelIdxSelectedOnMousePressEvent.isValid()) {
        CModelIdxTreeLoggers* pModelIdxTree = dynamic_cast<CModelIdxTreeLoggers*>(model());
        CIdxTreeEntry* pTreeEntry = static_cast<CIdxTreeEntry*>(m_modelIdxSelectedOnMouseReleaseEvent.internalPointer());
        if (pModelIdxTree != nullptr && pTreeEntry != nullptr) {
            CDlgEditEnumValue* pDlg = CDlgEditEnumValue::CreateInstance(
                /* strTitle    */ QCoreApplication::applicationName(),
                /* strObjName  */ "LogLevel",
                /* pWdgtParent */ this );
            pDlg->setValueName("LogLevel");
            pDlg->setComboItems(CEnumLogDetailLevel::s_arEnumEntries);
            pDlg->setEnumerator(0);
            if (pDlg->exec() == QDialog::Accepted) {
                try {
                    int iDetailLevel = pDlg->getEnumerator();
                    CEnumLogDetailLevel eDetailLevel(iDetailLevel);
                    pModelIdxTree->setLogLevel(pTreeEntry, eDetailLevel.enumerator());
                }
                catch (CException&) {
                }
            }
            CDlgEditEnumValue::DestroyInstance(pDlg);
            pDlg = nullptr;
        }
    }
}

//------------------------------------------------------------------------------
void CTreeViewIdxTreeLoggers::onActionNameSpaceSetLoggersDataFilterTriggered( bool i_bChecked )
//------------------------------------------------------------------------------
{
    if (m_modelIdxSelectedOnMousePressEvent.isValid()) {
        CModelIdxTreeLoggers* pModelIdxTree = dynamic_cast<CModelIdxTreeLoggers*>(model());
        CIdxTreeEntry* pTreeEntry = static_cast<CIdxTreeEntry*>(m_modelIdxSelectedOnMouseReleaseEvent.internalPointer());
        if (pModelIdxTree != nullptr && pTreeEntry != nullptr) {
            CDlgEditStringValue* pDlg = CDlgEditStringValue::CreateInstance(
                /* strTitle    */ QCoreApplication::applicationName(),
                /* strObjName  */ "DataFilter",
                /* pWdgtParent */ this );
            pDlg->setValueName("DataFilter");
            pDlg->setValue("");
            if (pDlg->exec() == QDialog::Accepted) {
                try {
                    QString strDataFilter = pDlg->getValue();
                    pModelIdxTree->setDataFilter(pTreeEntry, strDataFilter);
                }
                catch (CException&) {
                }
            }
            CDlgEditEnumValue::DestroyInstance(pDlg);
            pDlg = nullptr;
        }
    }
}
