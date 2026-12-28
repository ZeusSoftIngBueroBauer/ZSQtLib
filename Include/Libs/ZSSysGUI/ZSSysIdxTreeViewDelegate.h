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

#ifndef ZSSysGUI_IdxTreeViewDelegate_h
#define ZSSysGUI_IdxTreeViewDelegate_h

#include "ZSSysGUI/ZSSysGUIDllMain.h"

#include <QtWidgets/qstyleditemdelegate.h>

class QLineEdit;

namespace ZS::System
{
class CTrcAdminObj;
}

namespace ZS::System::GUI
{
//******************************************************************************
class ZSSYSGUIDLL_API CDelegateIdxTree : public QStyledItemDelegate
//******************************************************************************
{
    Q_OBJECT
public: // class methods
    static QString NameSpace() { return "ZS::System::GUI"; }
    static QString ClassName() { return "CDelegateIdxTree"; }
public: // ctors and dtor
    CDelegateIdxTree(QObject* i_pObjParent = nullptr);
    virtual ~CDelegateIdxTree();
public: // instance methods
    QLineEdit* nameColumnEditor();
public: // overridables of base class QStyledItemDelegate
    QWidget* createEditor(
        QWidget* i_pWdgtParent,
        const QStyleOptionViewItem& i_option,
        const QModelIndex& i_modelIdx ) const override;
    void setEditorData(
        QWidget* i_pWdgtEditor,
        const QModelIndex& i_modelIdx ) const override;
    void setModelData(
        QWidget* i_pWdgtEditor,
        QAbstractItemModel* i_pModel,
        const QModelIndex& i_modelIdx ) const override;
    void updateEditorGeometry(
        QWidget* i_pWdgtEditor,
        const QStyleOptionViewItem& i_option,
        const QModelIndex& i_modelIdx ) const override;
protected slots:
    void onEdtNameDestroyed( QObject* i_pWdgtEditor );
private: // copy ctor not implemented
    CDelegateIdxTree( const CDelegateIdxTree& );
private: // assignment operator not implemented
    CDelegateIdxTree& operator = ( const CDelegateIdxTree& );
private: // instance members
    /*!< Line edit to edit the name of the tree entry. */
    QLineEdit* m_pEdtName = nullptr;
    /*!< true if the destroyed signal of the line editor is connected to the onEdtNameDestroyed slot. */
    bool m_bEdtNameDestroyedSignalConnected = false;
    /*!< Trace admin object to control trace outputs of the class. */
    ZS::System::CTrcAdminObj* m_pTrcAdminObj = nullptr;

}; // class CDelegateIdxTree

} // namespace ZS::System::GUI

#endif // #ifndef ZSSysGUI_IdxTreeViewDelegate_h
