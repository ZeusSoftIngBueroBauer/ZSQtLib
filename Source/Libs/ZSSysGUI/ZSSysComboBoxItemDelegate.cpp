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

#include "ZSSysGUI/ZSSysComboBoxItemDelegate.h"
#include "ZSSys/ZSSysAux.h"
#include "ZSSys/ZSSysTrcMethod.h"
#include "ZSSys/ZSSysTrcServer.h"

#include <QtWidgets/qapplication.h>
#include <QtGui/qevent.h>
#include <QtGui/qpainter.h>
#include <QtWidgets/qcombobox.h>

#include "ZSSys/ZSSysMemLeakDump.h"

using namespace ZS::System;
using namespace ZS::System::GUI;


/*******************************************************************************
class CComboBoxItemDelegate : public QStyledItemDelegate
*******************************************************************************/

/*==============================================================================
public: // ctors and dtor
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Constructs the combo box item delegate.

    @param [in] i_pModel
        Model the delegate is assigned to. The model is used to query the list
        of available combo box items (as QList<SComboBoxItem>) via the item
        data role set by setItemDataRole() (defaults to Qt::AccessibleTextRole)
        and to set the current text selected by the user as the model data for
        the edited index (Qt::EditRole).
    @param [in] i_pWdgtParent
        Parent widget. May be nullptr.
*/
CComboBoxItemDelegate::CComboBoxItemDelegate(QAbstractItemModel* i_pModel, QWidget* i_pWdgtParent) :
//------------------------------------------------------------------------------
    QStyledItemDelegate(i_pWdgtParent),
    m_pModel(i_pModel),
    m_iItemDataRole(Qt::AccessibleTextRole),
    m_modelIdxEditorCreated(),
    m_pTrcAdminObj(nullptr),
    m_pTrcAdminObjPaint(nullptr)
{
    setObjectName(i_pModel->objectName());

    m_pTrcAdminObj = CTrcServer::GetTraceAdminObj(
        NameSpace(), ClassName());
    m_pTrcAdminObjPaint = CTrcServer::GetTraceAdminObj(
        NameSpace(), ClassName() + "::Paint");

    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strObjName         */ objectName(),
        /* strMethod          */ "ctor",
        /* strMethodInArgs    */ "" );
}

//------------------------------------------------------------------------------
/*! @brief Destroys the combo box item delegate and releases the trace admin
           objects used for method tracing.
*/
CComboBoxItemDelegate::~CComboBoxItemDelegate()
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strObjName         */ objectName(),
        /* strMethod          */ "dtor",
        /* strMethodInArgs    */ "" );

    if( m_pTrcAdminObj != nullptr ) {
        mthTracer.onAdminObjAboutToBeReleased();
        CTrcServer::ReleaseTraceAdminObj(m_pTrcAdminObj);
    }
    if( m_pTrcAdminObjPaint != nullptr ) {
        CTrcServer::ReleaseTraceAdminObj(m_pTrcAdminObjPaint);
    }
}

/*==============================================================================
public: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Sets the item data role used to query the list of available combo
           box items from the model.

    @param [in] i_iRole
        Item data role (e.g. Qt::UserRole or a custom role) under which the
        model returns the QList<SComboBoxItem> for the edited index. Defaults
        to Qt::AccessibleTextRole if not changed via this method.
*/
void CComboBoxItemDelegate::setItemDataRole(int i_iRole)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = qItemDataRole2Str(i_iRole);
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strObjName         */ objectName(),
        /* strMethod          */ "setItemDataRole",
        /* strMethodInArgs    */ strMthInArgs );

    m_iItemDataRole = i_iRole;
}

//------------------------------------------------------------------------------
/*! @brief Returns the item data role used to query the list of available combo
           box items from the model.

    @return Item data role currently set (defaults to Qt::AccessibleTextRole).
*/
int CComboBoxItemDelegate::itemDataRole() const
//------------------------------------------------------------------------------
{
    return m_iItemDataRole;
}

/*==============================================================================
public: // overridables of base class QObject
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Event filter installed on the combo box editor to open the pull
           down list as soon as the editor receives the focus.

    Without this event filter the user would have to click the combo box a
    second time (once to give it the focus by starting to edit the cell and
    once more to open the pull down list) to select an item. The event filter
    is removed from the combo box right after the popup has been shown for the
    first time to avoid focus glitches on subsequent focus events.

    @param [in] i_pObjSrc
        Object the event was sent to. Expected to be the QComboBox created by
        createEditor().
    @param [in] i_pEv
        Event to be filtered.

    @return Return value of the base class implementation
            QStyledItemDelegate::eventFilter().
*/
bool CComboBoxItemDelegate::eventFilter(QObject* i_pObjSrc, QEvent* i_pEv)
//------------------------------------------------------------------------------
{
    if (i_pEv->type() == QEvent::FocusIn) {
        QComboBox* pCmb = dynamic_cast<QComboBox*>(i_pObjSrc);
        if (pCmb != nullptr) {
            pCmb->showPopup();
            // Important to handle it only the first time,
            // otherwise will result in focus glitches
            pCmb->removeEventFilter(this);
        }
    }
    return QStyledItemDelegate::eventFilter(i_pObjSrc, i_pEv);
}

/*==============================================================================
public: // overridables of base class QStyledItemDelegate
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Paints the item.

    Currently just forwards to the base class implementation
    QStyledItemDelegate::paint(). This method uses its own, separate trace
    admin object (m_pTrcAdminObjPaint) as it may be called very frequently
    (e.g. on every repaint of the view) and tracing it together with the other,
    less frequently called methods of this class would flood the trace output.

    @param [in] i_pPainter
        Painter to be used to paint the item.
    @param [in] i_option
        Style options used to paint the item.
    @param [in] i_modelIdx
        Model index of the item to be painted.
*/
void CComboBoxItemDelegate::paint(
    QPainter* i_pPainter, const QStyleOptionViewItem& i_option, const QModelIndex& i_modelIdx) const
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjPaint, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "ModelIdx {" + qModelIndex2Str(i_modelIdx) + "}" +
            ", Data: " + i_modelIdx.data(Qt::DisplayRole).toString();
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObjPaint,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strObjName         */ objectName(),
        /* strMethod          */ "paint",
        /* strMethodInArgs    */ strMthInArgs );

    //QStyleOptionViewItem option = i_option;
    //option.text = "Hello World";
    //i_modelIdx.model()->data(i_modelIdx, Qt::DisplayRole).toString();
    //QApplication::style()->drawControl(QStyle::CE_ItemViewItem, &option, i_pPainter);
    QStyledItemDelegate::paint(i_pPainter, i_option, i_modelIdx);
}

//------------------------------------------------------------------------------
/*! @brief Creates the combo box editor used to edit the given index.

    The combo box is populated with the list of SComboBoxItem returned by the
    model for the item data role set by setItemDataRole() (defaults to
    Qt::AccessibleTextRole). Items with a valid icon are added together with
    their icon, items without an icon are added as plain text entries.

    An event filter is installed on the created combo box (see eventFilter())
    to automatically open the pull down list as soon as the combo box receives
    the focus, and the QComboBox::currentTextChanged signal is connected to
    onCmbCurrentTextChanged() to immediately update the model as soon as the
    user selects a different item.

    @param [in] i_pWdgtParent
        Parent widget to be used for the created combo box.
    @param [in] i_option
        Style options used to create the editor. Not used.
    @param [in] i_modelIdx
        Model index for which the editor is created. Used to query the list
        of available combo box items from the model.

    @return Pointer to the created QComboBox.
*/
QWidget* CComboBoxItemDelegate::createEditor(
    QWidget* i_pWdgtParent, const QStyleOptionViewItem& i_option, const QModelIndex& i_modelIdx) const
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "ModelIdx {" + qModelIndex2Str(i_modelIdx) + "}";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strObjName         */ objectName(),
        /* strMethod          */ "createEditor",
        /* strMethodInArgs    */ strMthInArgs );

    QComboBox* pCmb = new QComboBox(i_pWdgtParent);
    pCmb->installEventFilter(const_cast<CComboBoxItemDelegate*>(this));
    m_modelIdxEditorCreated = i_modelIdx;
    QObject::connect(
        pCmb, &QComboBox::currentTextChanged,
        this, &CComboBoxItemDelegate::onCmbCurrentTextChanged);
    QList<SComboBoxItem> arItems = i_modelIdx.data(m_iItemDataRole).value<QList<SComboBoxItem>>();
    for(const SComboBoxItem& item : arItems) {
        if (!item.m_icon.isNull()) {
            pCmb->addItem(item.m_icon, item.m_strText, item.m_userData);
        }
        else {
            pCmb->addItem(item.m_strText, item.m_userData);
        }
    }
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(QString(pCmb == nullptr ? "null" : "Cmb"));
    }
    return pCmb;
}

//------------------------------------------------------------------------------
/*! @brief Sets the data to be shown by the combo box editor.

    Sets the current text of the combo box to the value returned by the model
    for the Qt::EditRole of the given index.

    @param [in,out] i_pWdgtEditor
        Combo box editor created by createEditor() whose current text is to be
        set.
    @param [in] i_modelIdx
        Model index for which the editor data is to be set.
*/
void CComboBoxItemDelegate::setEditorData(
    QWidget* i_pWdgtEditor, const QModelIndex& i_modelIdx) const
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "ModelIdx {" + qModelIndex2Str(i_modelIdx) + "}";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strObjName         */ objectName(),
        /* strMethod          */ "setEditorData",
        /* strMethodInArgs    */ strMthInArgs );

    QComboBox* pCmb = dynamic_cast<QComboBox*>(i_pWdgtEditor);
    QString strText = i_modelIdx.model()->data(i_modelIdx, Qt::EditRole).toString();
    pCmb->setCurrentText(strText);
}

//------------------------------------------------------------------------------
/*! @brief Sets the data entered by the user via the combo box editor as the
           model data.

    @param [in] i_pWdgtEditor
        Combo box editor created by createEditor() whose current text is to be
        written to the model.
    @param [in,out] i_pModel
        Model the data is to be written to. Must be the same model the
        delegate was constructed with, otherwise an exception
        (EResultInternalProgramError) is thrown.
    @param [in] i_modelIdx
        Model index the current text of the combo box is to be set for
        (Qt::EditRole).
*/
void CComboBoxItemDelegate::setModelData(
    QWidget* i_pWdgtEditor, QAbstractItemModel* i_pModel, const QModelIndex& i_modelIdx) const
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "ModelIdx {" + qModelIndex2Str(i_modelIdx) + "}";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strObjName         */ objectName(),
        /* strMethod          */ "setModelData",
        /* strMethodInArgs    */ strMthInArgs );
    if (i_pModel != m_pModel) {
        throw CException(__FILE__, __LINE__, EResultInternalProgramError);
    }
    QComboBox* pCmb = dynamic_cast<QComboBox*>(i_pWdgtEditor);
    i_pModel->setData(i_modelIdx, pCmb->currentText(), Qt::EditRole);
}

//------------------------------------------------------------------------------
/*! @brief Updates the geometry of the combo box editor.

    Simply applies the rectangle provided by the style options to the editor.

    @param [in,out] i_pWdgtEditor
        Combo box editor created by createEditor() whose geometry is to be
        updated.
    @param [in] i_option
        Style options providing the rectangle (i_option.rect) the editor
        should be placed at.
    @param [in] i_modelIdx
        Model index the editor is assigned to. Not used.
*/
void CComboBoxItemDelegate::updateEditorGeometry(
    QWidget* i_pWdgtEditor, const QStyleOptionViewItem& i_option, const QModelIndex& i_modelIdx) const
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Rect {" + qRect2Str(i_option.rect) + ", ModelIdx {" + qModelIndex2Str(i_modelIdx) + "}";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strObjName         */ objectName(),
        /* strMethod          */ "updateEditorGeometry",
        /* strMethodInArgs    */ strMthInArgs );

    i_pWdgtEditor->setGeometry(i_option.rect);
}

/*==============================================================================
protected slots:
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Slot connected to the QComboBox::currentTextChanged signal of the
           combo box editor created by createEditor().

    Writes the newly selected text directly into the model (Qt::EditRole) for
    the model index the editor was created for, so the change becomes visible
    immediately without the user having to close the editor first.

    @param [in] i_strText
        Text of the item newly selected by the user.
*/
void CComboBoxItemDelegate::onCmbCurrentTextChanged(const QString& i_strText)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_strText;
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strObjName         */ objectName(),
        /* strMethod          */ "onCmbCurrentTextChanged",
        /* strMethodInArgs    */ strMthInArgs );

    m_pModel->setData(m_modelIdxEditorCreated, i_strText, Qt::EditRole);
}
