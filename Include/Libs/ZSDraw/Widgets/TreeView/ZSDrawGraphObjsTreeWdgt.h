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

#ifndef ZSDraw_GraphObjsTreeWdgt_h
#define ZSDraw_GraphObjsTreeWdgt_h

#include "ZSDraw/Widgets/TreeView/ZSDrawGraphObjsTreeModel.h"
#include "ZSSysGUI/ZSSysIdxTreeModel.h"

#include <QtWidgets/qwidget.h>

class QModelIndex;
class QPushButton;
class QSettings;
class QHBoxLayout;
class QVBoxLayout;

namespace ZS::System
{
class CTrcAdminObj;
}

namespace ZS::Draw
{
class CDrawingView;
class CTreeViewGraphObjs;

//******************************************************************************
/*! @brief Widget showing graphical objects of a drawing scene in a tree view
           along with a toolbar to control the tree view.

    The widget consists of
    - a header line with push buttons to toggle the view mode (showing the
      navigation panel only or the navigation panel together with node content),
      to resize rows and columns of the tree view to their contents, to expand
      or collapse all tree items and to change the sort order, and
    - the tree view (CTreeViewGraphObjs) itself, listing the graphical objects
      of the drawing scene belonging to the given drawing view.

    Selecting a row in the tree view emits the currentRowChanged() signal so
    that other widgets (e.g. a properties widget) can react to the changed
    selection.
*/
class ZSDRAWDLL_API CWdgtGraphObjsTree : public QWidget
//******************************************************************************
{
    Q_OBJECT
public: // class methods
    static QString NameSpace() { return "ZS::Draw"; }
    static QString ClassName() { return "CWdgtGraphObjsTree"; }
public: // type definitions and constants
    enum class EViewMode {
        NavPanelOnly           = 0,
        NavPanelAndNodeContent = 1,
        Count,
        Undefined
    };
    static QString viewMode2Str( EViewMode i_eVal, int i_alias = ZS::System::EEnumEntryAliasStrName );
    static QPixmap viewMode2Pixmap( EViewMode i_eVal, const QSize& i_sz = QSize(24,24));
    static EViewMode str2ViewMode( const QString& i_str );
public: // ctors and dtor
    CWdgtGraphObjsTree(
        CDrawingView* i_pDrawingView,
        QWidget* i_pWdgtParent = nullptr,
        Qt::WindowFlags i_wflags = Qt::WindowFlags() );
    virtual ~CWdgtGraphObjsTree();
signals:
    void viewModeChanged( const QString& i_strViewMode );
    void currentRowChanged( const QModelIndex& i_modelIdxCurr, const QModelIndex& i_modelIdxPrev );
public: // instance methods
    void saveState(QSettings& i_settings) const;
    void restoreState(const QSettings& i_settings);
public: // instance methods
    EViewMode viewMode() const { return m_viewMode; }
    CTreeViewGraphObjs* treeView() { return m_pTreeView; }
protected slots:
    void onBtnViewModeClicked( bool i_bChecked );
    void onBtnTreeViewResizeRowsAndColumnsToContentsClicked( bool i_bChecked );
    void onBtnTreeViewExpandAllClicked( bool i_bChecked );
    void onBtnTreeViewCollapseAllClicked( bool i_bChecked );
    void onBtnSortOrderClicked( bool i_bChecked );
protected slots:
    void onTreeViewSortOrderChanged(ZS::System::GUI::EIdxTreeSortOrder i_sortOrder);
    void onTreeViewCurrentRowChanged( const QModelIndex& i_modelIdxCurr, const QModelIndex& i_modelIdxPrev );
private: // auxiliary methods (tracing)
    void emit_currentRowChanged( const QModelIndex& i_modelIdxCurr, const QModelIndex& i_modelIdxPrev );
protected: // instance members
    /*! Drawing view whose drawing scene's graphical objects are shown in
        the tree view. */
    CDrawingView* m_pDrawingView = nullptr;
    /*! Fixed size (width and height) used for all push buttons of the
        header line. */
    QSize m_szBtns;
    /*! Current view mode of the widget, controlling whether only the
        navigation panel (tree view) or the navigation panel together with
        node content is shown. */
    EViewMode m_viewMode = EViewMode::NavPanelOnly;
    /*! Main vertical layout of the widget containing the header line and
        the tree view. */
    QVBoxLayout* m_pLytMain = nullptr;
    /*! Horizontal layout of the header line containing the push buttons
        to control the tree view. */
    QHBoxLayout* m_pLytHeadLine = nullptr;
    /*! Push button used to toggle the view mode between NavPanelOnly and
        NavPanelAndNodeContent. */
    QPushButton* m_pBtnViewMode = nullptr;
    /*! Push button used to resize all rows and columns of the tree view
        to their contents. */
    QPushButton* m_pBtnTreeViewResizeRowsAndColumnsToContents = nullptr;
    /*! Push button used to expand all branches of the tree view. */
    QPushButton* m_pBtnTreeViewExpandAll = nullptr;
    /*! Push button used to collapse all branches of the tree view. */
    QPushButton* m_pBtnTreeViewCollapseAll = nullptr;
    /*! Push button used to toggle the sort order of the tree view between
        "As Configured" and "Alphabetically Sorted". */
    QPushButton* m_pBtnSortOrder = nullptr;
    /*! Tree view widget showing the graphical objects of the drawing scene
        belonging to the drawing view. */
    CTreeViewGraphObjs* m_pTreeView = nullptr;
    /*! Trace admin object to control trace outputs of the class. */
    ZS::System::CTrcAdminObj* m_pTrcAdminObj = nullptr;

}; // class CWdgtGraphObjsTree

} // namespace ZS::Draw

#endif // #ifndef ZSDraw_GraphObjsTreeWdgt_h
