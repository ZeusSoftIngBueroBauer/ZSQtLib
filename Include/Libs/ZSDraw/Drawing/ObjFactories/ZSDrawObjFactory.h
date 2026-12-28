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

#ifndef ZSDraw_ObjFactory_h
#define ZSDraw_ObjFactory_h

#include "ZSDraw/Common/ZSDrawCommon.h"
#include "ZSDraw/Drawing/GraphObjs/ZSDrawGraphObj.h"
#include "ZSSys/ZSSysErrResult.h"

#include <QtCore/qobject.h>
#include <QtCore/qsize.h>
#include <QtGui/qpixmap.h>

class QGraphicsScene;
class QGraphicsItem;
class QXmlStreamReader;
class QXmlStreamWriter;

namespace ZS::System
{
class CTrcAdminObj;
}

namespace ZS::Draw
{
class CDrawingScene;
class CDrawSettings;
class CGraphObj;
class CGraphObjGroup;
class CGraphObjLabel;
class CObjFactoriesIdxTree;
class CPhysValPoint;

//******************************************************************************
/*! 
    TODO: Introduce class CObjFactories (or FactoryContainer).
*/
class ZSDRAWDLL_API CObjFactory : public QObject, public ZS::System::CIdxTreeEntry
//******************************************************************************
{
public: // class methods
    /*! Returns the namespace the class belongs to. */
    static QString NameSpace() { return "ZS::Draw"; }
    /*! Returns the class name. */
    static QString ClassName() { return "CObjFactory"; }
public: // class members
    /*! Separator used to name group of factories. */
    static const QString c_strGroupSeparater;   // = "::"
    /*! Group name of the factories to create the standard shapes (Line, Point, Rect, etc).
        The group name together with the type as string of the graphical objects must be unique
        and is used to add the object factory to the index tree of all registered factories. */
    static const QString c_strGroupNameStandardShapes; // = "Standard Shapes"
    /*! Group name of the factories to create connections (ConnectionLine, ConnectionPoint).
        The group name together with the type as string of the graphical objects must be unique
        and is used to add the object factory to the index tree of all registered factories. */
    static const QString c_strGroupNameConnections;    // = "Connections"
    /*! Group name for selection points. */
    static const QString c_strGroupNameSelectionPoints; // = "Selection Points"
public: // class methods
    //static int getObjFactoriesCount();
    //static CObjFactory* getObjFactory(int i_idx);
    static bool isFactoryGroupRegistered(const QString& i_strGroupName);
    static CObjFactory* findObjFactory(const QString& i_strGraphObjPath);
    static CObjFactory* findObjFactory(const QString& i_strGroupName, int i_iGraphObjType);
    static CObjFactory* findObjFactory(const QString& i_strGroupName, const QString& i_strGraphObjType);
public: // class methods
    static CObjFactoriesIdxTree* IdxTree() { return s_pIdxTree; }
protected: // ctor
    CObjFactory(
        const QString& i_strGroupName,
        const QString& i_strTraceAdminNameSpace,
        const QString& i_strClassName,
        EGraphObjType i_eGraphObjType,
        const QString& i_strGraphObjType,
        const QPixmap& i_pxmToolIcon = QPixmap() );
public: // dtor
    virtual ~CObjFactory();
public: // must overridables of base class CIdxTreeEntry
    CIdxTreeEntry* clone() const override;
    void assign(const CIdxTreeEntry& i_other) override;
public: // interface methods
    virtual QString graphObjTypeName() const = 0;
    virtual QString graphObjNamePrefix() const = 0;
    virtual int getNumberOfCreatedGraphObjects() const = 0;
    virtual CGraphObj* createGraphObj(
        CDrawingScene* i_pDrawingScene,
        const CDrawSettings& i_drawSettings = CDrawSettings(EGraphObjTypeUndefined)) const = 0;
    virtual CGraphObj* createGraphObj(
        CDrawingScene* i_pDrawingScene,
        const CPhysValPoint& i_physValPoint,
        const CDrawSettings& i_drawSettings = CDrawSettings(EGraphObjTypeUndefined)) const = 0;
    virtual ZS::System::SErrResultInfo saveGraphObj(
        CGraphObj* i_pGraphObj,
        QXmlStreamWriter& i_xmlStreamWriter) const = 0;
    virtual CGraphObj* loadGraphObj(
        CDrawingScene* i_pDrawingScene,
        CGraphObjGroup* i_pGraphObjGroupParent,
        const QString& i_strObjName,
        QXmlStreamReader& i_xmlStreamReader) const = 0;
public: // instance methods
    QString groupName() const { return m_strGroupName; }
    EGraphObjType graphObjType() const { return m_eGraphObjType; }
    QString graphObjTypeAsString() const { return m_strName; }
public: // instance methods
    void setToolIconPixmap( const QPixmap& i_pxm );
    QPixmap toolIconPixmap() const { return m_pxmToolIcon; }
public: // instance methods
    //void setFileDir( const QString& i_strFileDir );
    //QString fileDir() const { return m_strFileDir; }
    //void setFileName( const QString& i_strFileName );
    //QString fileName() const { return m_strFileName; }
    //void setFilePath( const QString& i_strFilePath );
    //QString filePath() const;
public: // overridables
    virtual QString getInitialObjName() const;
    virtual bool hasInitialSize() const { return false; }
    virtual QSizeF initialSize() const { return QSizeF(); }
protected: // class methods
    static void saveGraphObjTextLabels(CGraphObj* i_pGraphObj, QXmlStreamWriter& i_xmlStreamWriter);
    static QList<SLabelAnchorDscr> loadGraphObjTextLabels(QXmlStreamReader& i_xmlStreamReade);
    static void saveGraphObjGeometryLabels(CGraphObj* i_pGraphObj, QXmlStreamWriter& i_xmlStreamWriter);
    static QList<SLabelAnchorDscr> loadGraphObjGeometryLabels(QXmlStreamReader& i_xmlStreamReader);
    static void saveGraphObjConnectionPoints(CGraphObj* i_pGraphObj, QXmlStreamWriter& i_xmlStreamWriter);
    static QList<SLabelAnchorDscr> loadGraphObjConnectionPoints(QXmlStreamReader& i_xmlStreamReader);
protected: // class members
    /*! Counts the number of created object factories. On creating the first factory, the index tree is created.
        On destroying the factories, the counter is decremented and if the counter reaches 0 the index is destroyed. */
    static int s_iInstCount;
    static CObjFactoriesIdxTree* s_pIdxTree;
protected: // instance members
    /*!< To group the factory in index tree (e.g. "Draw::Standard Shapes", "Draw::Widgets", "Draw::Electricity") */
    QString m_strGroupName;
    /*!< Type of the graphic items created by this factory. */
    EGraphObjType m_eGraphObjType = EGraphObjTypeUndefined;
    /*!< Pixmap for icon to indicate the graphic items created by this factory in the index tree. */
    QPixmap m_pxmToolIcon;
    /*!< The file's path (which may be absolute or relative). This doesn't include the file name. */
    QString m_strFileDir;
    /*!< Name of the file, excluding the path. */
    QString m_strFileName;
    /*!< Trace admin object. */
    ZS::System::CTrcAdminObj* m_pTrcAdminObj = nullptr;

}; // class CObjFactory

} // namespace ZS::Draw

#endif // #ifndef ZSDraw_GraphObj_h
