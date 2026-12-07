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

#ifndef ZDraw_GraphObjsWdgt_h
#define ZDraw_GraphObjsWdgt_h

#include "ZSDraw/Common/ZSDrawDllMain.h"
#include "ZSSys/ZSSysEnumEntry.h"

#include <QtCore/qabstractitemmodel.h>
#include <QtWidgets/qwidget.h>

class QPushButton;
class QSettings;
class QSplitter;
class QHBoxLayout;
class QVBoxLayout;

namespace ZS::System
{
class CTrcAdminObj;
}

namespace ZS::Draw
{
class CDrawingView;
class CWdgtGraphObjsTree;
class CWdgtStackGraphObjsProperties;

//******************************************************************************
/*! @brief Widget combining the tree view of graphical objects of a drawing
           scene with a stacked widget showing the properties of the currently
           selected graphical object.

    The widget consists of a splitter containing
    - the tree view (CWdgtGraphObjsTree) listing the graphical objects of the
      drawing scene belonging to the given drawing view and
    - a stacked widget (CWdgtStackGraphObjsProperties) showing the properties
      page matching the type of the currently selected graphical object.

    Selecting a row in the tree view updates the stacked widget to show the
    properties page of the corresponding graphical object.
*/
class ZSDRAWDLL_API CWdgtGraphObjs : public QWidget
//******************************************************************************
{
    Q_OBJECT
public: // class methods
    static QString NameSpace() { return "ZS::Draw"; }
    static QString ClassName() { return "CWdgtGraphObjs"; }
public: // ctors and dtor
    CWdgtGraphObjs(
        CDrawingView* i_pDrawingView,
        QWidget* i_pWdgtParent = nullptr,
        Qt::WindowFlags i_wflags = Qt::WindowFlags() );
    virtual ~CWdgtGraphObjs();
public: // instance methods
    void saveState(QSettings& i_settings) const;
    void restoreState(const QSettings& i_settings);
protected slots:
    void onWdgtTreeViewModeChanged(const QString& i_strViewMode);
    void onWdgtTreeViewCurrentRowChanged(const QModelIndex& i_modelIdxCurr, const QModelIndex& i_modelIdxPrev);
    void selectModelIdxPrev();
protected: // instance members
    /*! Drawing view whose graphical objects are shown in the tree view and
        whose properties are shown in the stacked properties widget. */
    CDrawingView* m_pDrawingView = nullptr;
    /*! Main vertical layout of the widget containing the splitter. */
    QVBoxLayout* m_pLytMain = nullptr;
    /*! Splitter dividing the tree view (left) and the stacked properties
        widget (right). */
    QSplitter* m_pSplitter = nullptr;
    /*! Tree view widget showing the hierarchy of graphical objects of the
        drawing scene belonging to the drawing view. */
    CWdgtGraphObjsTree* m_pWdgtTreeView = nullptr;
    /*! Model index selected before the current selection change in the tree
        view. Used to restore the previous selection if the stacked properties
        widget rejects switching to the newly selected graphical object. */
    QModelIndex m_modelIdxPrev;
    /*! Stacked widget showing the properties page matching the type of the
        currently selected graphical object. */
    CWdgtStackGraphObjsProperties* m_pWdgtStackGraphObjsProperties = nullptr;
    /*! Trace admin object to control trace outputs of the class. */
    ZS::System::CTrcAdminObj* m_pTrcAdminObj = nullptr;

}; // class CWdgtGraphObjs

} // namespace ZS::Draw

#endif // #ifndef ZDraw_GraphObjsWdgt_h
