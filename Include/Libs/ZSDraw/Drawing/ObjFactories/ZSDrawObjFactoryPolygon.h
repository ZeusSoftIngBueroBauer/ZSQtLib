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

#ifndef ZSDraw_ObjFactoryPolygon_h
#define ZSDraw_ObjFactoryPolygon_h

#include "ZSDraw/Common/ZSDrawDllMain.h"
#include "ZSDraw/Drawing/ObjFactories/ZSDrawObjFactory.h"

namespace ZS::Draw
{
//******************************************************************************
class ZSDRAWDLL_API CObjFactoryPolygon : public CObjFactory
//******************************************************************************
{
public: // class methods
    /*! Returns the namespace the class belongs to. */
    static QString NameSpace() { return "ZS::Draw"; }
    /*! Returns the class name. */
    static QString ClassName() { return "CObjFactoryPolygon"; }
public: // ctors and dtor
    CObjFactoryPolygon( const QPixmap& i_pxmToolIcon = QPixmap() );
    ~CObjFactoryPolygon() override;
protected: // ctor (used by derived classes, e.g. CObjFactoryPolyline)
    CObjFactoryPolygon(
        const QString& i_strClassName,
        EGraphObjType i_eGraphObjType,
        const QString& i_strGraphObjType,
        const QPixmap& i_pxmToolIcon = QPixmap() );
public: // interface methods of base class CObjFactory
    QString graphObjTypeName() const override { return graphObjType2Str(EGraphObjTypePolygon); }
    QString graphObjNamePrefix() const override { return graphObjType2Str(EGraphObjTypePolygon); }
    int getNumberOfCreatedGraphObjects() const override;
    CGraphObj* createGraphObj(
        CDrawingScene* i_pDrawingScene,
        const CDrawSettings& i_drawSettings = CDrawSettings(EGraphObjTypePolygon)) const override;
    CGraphObj* createGraphObj(
        CDrawingScene* i_pDrawingScene,
        const CPhysValPoint& i_physValPoint,
        const CDrawSettings& i_drawSettings = CDrawSettings(EGraphObjTypePolygon)) const override;
    ZS::System::SErrResultInfo saveGraphObj(
        CGraphObj* i_pGraphObj,
        QXmlStreamWriter& i_xmlStreamWriter) const override;
    CGraphObj* loadGraphObj(
        CDrawingScene* i_pDrawingScene,
        CGraphObjGroup* i_pGraphObjGroupParent,
        const QString& i_strObjName,
        QXmlStreamReader& i_xmlStreamReader) const override;

}; // class CObjFactoryPolygon

} // namespace ZS::Draw

#endif // #ifndef ZSDraw_ObjFactoryPolygon_h
