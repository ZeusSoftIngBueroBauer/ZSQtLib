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

#ifndef ZSDraw_ObjFactories_h
#define ZSDraw_ObjFactories_h

#include "ZSDraw/Common/ZSDrawCommon.h"

namespace ZS::System
{
class CIdxTree;
class CTrcAdminObj;
}

namespace ZS::Draw
{
class CObjFactory;

//******************************************************************************
/*! @brief Container for registered object factories.
*/
class ZSDRAWDLL_API CObjFactories : public QObject
//******************************************************************************
{
public: // class methods
    static QString NameSpace() { return "ZS::Draw"; }
    static QString ClassName() { return "CObjFactories"; }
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
public: // class methods
    static bool isFactoryGroupRegistered(const QString& i_strGroupName);
    static CObjFactory* getObjFactory(const QString& i_strFactoryPath);
    static CObjFactory* getObjFactory(const QString& i_strGroupName, EGraphObjType i_iGraphObjType);
    static CObjFactory* getObjFactory(const QString& i_strGroupName, const QString& i_strGraphObjType);
    static void addObjFactory(CObjFactory* i_pObjFactory);
    static void removeObjFactory(CObjFactory* i_pObjFactory);
protected: // class methods
    static CObjFactories* createInstance();
    static CObjFactories* getInstance();
    static void destroyInstance(CObjFactories* i_pObjFactories);
protected: // ctors and dtor
    CObjFactories();
    virtual ~CObjFactories();
public: // instance methods
    //ZS::System::CIdxTree* idxTree() { return m_pIdxTree; }
protected: // instance members
    ZS::System::CIdxTree* m_pIdxTree = nullptr;

}; // class CObjFactories

} // namespace ZS::Draw

#endif // #ifndef ZSDraw_ObjFactories_h
