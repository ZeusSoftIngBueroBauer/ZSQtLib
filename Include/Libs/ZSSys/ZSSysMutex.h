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

#ifndef ZSSys_Mutex_h
#define ZSSys_Mutex_h

#include <QtCore/qmutex.h>
#include <QtCore/qstring.h>

#include "ZSSys/ZSSysDllMain.h"
#include "ZSSys/ZSSysCommon.h"

namespace ZS::System
{
#ifdef ZS_TRACE_MUTEXES
class CTrcAdminObj;
class CTrcMthFile;
#endif

//******************************************************************************
/*! @brief Wrapper around the QMutex class with the possibility to trace
           the method class using the ZSTrcServer.
*/
//******************************************************************************
class ZSSYSDLL_API CMutex : public QMutex
{
    static QString NameSpace() { return "ZS::System"; }
    static QString ClassName() { return "CMutex"; }
public: // ctors and dtor
    CMutex(const QString& i_strObjName);
    CMutex(const QString& i_strObjName, EMethodTraceDetailLevel i_eTrcMthFileDetailLevel);
    virtual ~CMutex();
public: // instance methods
    void setObjectName(const QString& i_strObjName);
    QString objectName() const;
    #ifdef ZS_TRACE_MUTEXES
    CTrcMthFile* traceMethodFile();
    EMethodTraceDetailLevel traceMethodFileDetailLevel() const;
    #endif
public: // instance methods
    void lock();
    bool tryLock(int i_timeout_ms = 0);
    bool try_lock();
    template <typename Rep, typename Period>
    bool try_lock_for(std::chrono::duration<Rep, Period> i_duration);
    template <typename Clock, typename Duration>
    bool try_lock_until(std::chrono::time_point<Clock, Duration> i_timePoint);
    void unlock();
    bool isLocked() const;
    int lockCount() const;
public: // auxiliary methods
    bool isMethodTraceActive( EMethodTraceDetailLevel i_eFilterDetailLevel ) const;
    EMethodTraceDetailLevel getMethodTraceDetailLevel() const;
private: // instance members
    /*!< Descriptive name of the mutex. */
    QString m_strObjName;
    /*! Flag indicated whether the mutex is locked. */
    int m_iLockCount = 0;
    #ifdef ZS_TRACE_MUTEXES
    /*<! Trace detail level used if the method trace of the client got to be output
         directly to a trace method file and not through the trace server. */
    EMethodTraceDetailLevel m_eTrcMthFileDetailLevel = EMethodTraceDetailLevel::None;
    /*<! Reference to local trace method file. Used if the Mutex belongs to
         the trace server itself and tracing through trace server cannot be used. */
    CTrcMthFile* m_pTrcMthFile = nullptr;
     /*!< Trace admin object to control the method trace if used by trace server. */
    CTrcAdminObj* m_pTrcAdminObj = nullptr;
    #endif
};

//******************************************************************************
/*! @brief Wrapper around the QMutex class with the possibility to trace
           the method class using the ZSTrcServer.
*/
//******************************************************************************
class ZSSYSDLL_API CRecursiveMutex : public QRecursiveMutex
{
    static QString NameSpace() { return "ZS::System"; }
    static QString ClassName() { return "CRecursiveMutex"; }
public: // ctors and dtor
    CRecursiveMutex(const QString& i_strObjName);
    CRecursiveMutex( const QString& i_strObjName, EMethodTraceDetailLevel i_eTrcMthFileDetailLevel);
    virtual ~CRecursiveMutex();
public: // instance methods
    void setObjectName(const QString& i_strObjName);
    QString objectName() const;
    #ifdef ZS_TRACE_MUTEXES
    CTrcMthFile* traceMethodFile();
    EMethodTraceDetailLevel traceMethodFileDetailLevel() const;
    #endif
public: // instance methods
    void lock();
    bool tryLock(int i_timeout_ms = 0);
    bool try_lock();
    template <typename Rep, typename Period>
    bool try_lock_for(std::chrono::duration<Rep, Period> i_duration);
    template <typename Clock, typename Duration>
    bool try_lock_until(std::chrono::time_point<Clock, Duration> i_timePoint);
    void unlock();
    bool isLocked() const;
    int lockCount() const;
public: // auxiliary methods
    bool isMethodTraceActive( EMethodTraceDetailLevel i_eFilterDetailLevel ) const;
    EMethodTraceDetailLevel getMethodTraceDetailLevel() const;
private: // instance members
    /*! Descriptive name of the mutex. */
    QString m_strObjName;
    /*! Flag indicated whether the mutex is locked. */
    int m_iLockCount = 0;
    #ifdef ZS_TRACE_MUTEXES
    /*<! Trace detail level used if the method trace of the client got to be output
         directly to a trace method file and not through the trace server. */
    EMethodTraceDetailLevel m_eTrcMthFileDetailLevel = EMethodTraceDetailLevel::None;
    /*<! Reference to local trace method file. Used if the Mutex belongs to
         the trace server itself and tracing through trace server cannot be used. */
    CTrcMthFile* m_pTrcMthFile = nullptr;
     /*!< Trace admin object to control the method trace if used by trace server. */
    CTrcAdminObj* m_pTrcAdminObj = nullptr;
    #endif
};

//******************************************************************************
/*! @brief Wrapper around the QMutexLocker class with the possibility to trace
           the method class using the ZSTrcServer.
*/
//******************************************************************************
class ZSSYSDLL_API CMutexLocker
{
    static QString NameSpace() { return "ZS::System"; }
    static QString ClassName() { return "CMutexLocker"; }
public: // ctors and dtor
    CMutexLocker(CMutex* i_pMutex);
    CMutexLocker(CRecursiveMutex* i_pMutex);
    virtual ~CMutexLocker();
public: // instance methods
    QString objectName() const;
public: // instance methods
    void relock();
    void unlock();
public: // auxiliary methods
    bool isMethodTraceActive( EMethodTraceDetailLevel i_eFilterDetailLevel ) const;
    EMethodTraceDetailLevel getMethodTraceDetailLevel() const;
private: // instance members
    /*!< Mutex to be locked and unlocked. */
    CMutex* m_pMtx = nullptr;
    /*!< Recursive mutex to be locked and unlocked. */
    CRecursiveMutex* m_pRecursiveMtx = nullptr;
    #ifdef ZS_TRACE_MUTEXES
    /*<! Trace detail level used if the method trace of the client got to be output
         directly to a trace method file and not through the trace server. */
    EMethodTraceDetailLevel m_eTrcMthFileDetailLevel = EMethodTraceDetailLevel::None;
    /*<! Reference to local trace method file. Used if the Mutex belongs to
         the trace server itself and tracing through trace server cannot be used. */
    CTrcMthFile* m_pTrcMthFile = nullptr;
     /*!< Trace admin object to control the method trace if used by trace server. */
    CTrcAdminObj* m_pTrcAdminObj = nullptr;
    #endif
};

} // namespace ZS::System

#endif // #ifndef ZSSys_Mutex_h
