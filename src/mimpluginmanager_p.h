/* * This file is part of Maliit framework *
 *
 * Copyright (C) 2010 Nokia Corporation and/or its subsidiary(-ies).
 * All rights reserved.
 *
 * Copyright (C) 2014-2021 LG Electronics, Inc.
 *
 * Contact: maliit-discuss@lists.maliit.org
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License version 2.1 as published by the Free Software Foundation
 * and appearing in the file LICENSE.LGPL included in the packaging
 * of this file.
 */

#ifndef MIMPLUGINMANAGER_P_H
#define MIMPLUGINMANAGER_P_H

#include <maliit/namespace.h>

#include "mattributeextensionid.h"
#include "minputmethodhost.h"
#include "mimonscreenplugins.h"
#include "mimsettings.h"
#include "mimhwkeyboardtracker.h"
#include <maliit/settingdata.h>
#include <maliit/plugins/abstractpluginsetting.h>
#include "windowgroup.h"
#include "abstractplatform.h"

#include <QtCore>
#include <QTimer>

namespace Maliit {
namespace Plugins {
    class InputMethodPlugin;
}
}

class MInputContextConnection;
class MIMPluginManager;
class MAttributeExtensionManager;
class MSharedAttributeExtensionManager;
class MImSettings;
class MAbstractInputMethod;
class MIMPluginManagerAdaptor;

/* Internal class only! Interfaces here change, internal developers only*/
class PluginSetting : public Maliit::Plugins::AbstractPluginSetting
{
    Q_OBJECT

public:
    PluginSetting(const QString &shortKey, const QString &fullKey, const QVariant &value);

    virtual QString key() const;
    virtual QVariant value() const;
    virtual QVariant value(const QVariant &def) const;
    virtual void set(const QVariant &val);
    virtual void unset();

private:
    QString pluginKey;
    MImSettings setting;
    QVariant defaultValue;
};

/* Internal class only! Interfaces here change, internal developers only*/
class MIMPluginManagerPrivate
{
    Q_DECLARE_PUBLIC(MIMPluginManager)
public:
    using PluginState = QSet<Maliit::HandlerState>;

    enum ShowInputMethodRequest {
        DontShowInputMethod,
        ShowInputMethod
    };

    struct PluginDescription {
        MAbstractInputMethod *inputMethod;
        MInputMethodHost *imHost;
        PluginState state;
        Maliit::SwitchDirection lastSwitchDirection;
        QString pluginId; // the library filename is used as ID
        QPluginLoader *loader;
        QSharedPointer<Maliit::WindowGroup> windowGroup;
    };

    using Plugins = QMap<Maliit::Plugins::InputMethodPlugin *, PluginDescription>;
    using ActivePlugins = QSet<Maliit::Plugins::InputMethodPlugin *>;
    using HandlerMap = QMap<Maliit::HandlerState, Maliit::Plugins::InputMethodPlugin *>;

    MIMPluginManagerPrivate(const QSharedPointer<MInputContextConnection>& connection,
                            const QSharedPointer<Maliit::AbstractPlatform> &platform,
                            MIMPluginManager *p);
    virtual ~MIMPluginManagerPrivate();

    void autoDetectEnabledSubViews(const QString &plugin);

    void activatePlugin(Maliit::Plugins::InputMethodPlugin *plugin);
    void loadPlugins(QStringList &pluginDirs);
    Maliit::Plugins::InputMethodPlugin* loadPlugin(const QDir &dir, const QString &fileName);
    bool unloadPlugin(Maliit::Plugins::InputMethodPlugin *plugin);
    void addHandlerMap(Maliit::HandlerState state, const QString &pluginId);
    void registerSettings();
    void registerSettings(const MImPluginSettingsInfo &info);
    MImPluginSettingsInfo globalSettings() const;
    void setActiveHandlers(const QSet<Maliit::HandlerState> &states);
    QSet<Maliit::HandlerState> activeHandlers() const;
    void deactivatePlugin(Maliit::Plugins::InputMethodPlugin *plugin);

    void replacePlugin(Maliit::SwitchDirection direction, Maliit::Plugins::InputMethodPlugin *source,
                       Plugins::iterator replacement, const QString &subViewId);
    bool switchPlugin(Maliit::SwitchDirection direction, MAbstractInputMethod *initiator);
    bool switchPlugin(const QString &pluginId,
                      MAbstractInputMethod *initiator,
                      const QString &subViewId = QString());
    bool trySwitchPlugin(Maliit::SwitchDirection direction,
                         Maliit::Plugins::InputMethodPlugin *source,
                         Plugins::iterator replacement,
                         const QString &subViewId = QString());
    void changeHandlerMap(Maliit::Plugins::InputMethodPlugin *origin,
                          Maliit::Plugins::InputMethodPlugin *replacement,
                          const QSet<Maliit::HandlerState>& states);

    QStringList loadedPluginsNames() const;
    QStringList loadedPluginsNames(Maliit::HandlerState state) const;
    QList<MImPluginDescription> pluginDescriptions(Maliit::HandlerState /*state*/) const;
    Plugins::const_iterator findEnabledPlugin(Plugins::const_iterator current,
                                              Maliit::SwitchDirection direction,
                                              Maliit::HandlerState state) const;
    void filterEnabledSubViews(QMap<QString, QString> &subViews,
                               const QString &pluginId,
                               Maliit::HandlerState state) const;
    void append(QList<MImSubViewDescription> &list,
                const QMap<QString, QString> &map,
                const QString &pluginId) const;
    QList<MImSubViewDescription> surroundingSubViewDescriptions(Maliit::HandlerState state) const;
    QStringList activePluginsNames() const;
    QString activePluginsName(Maliit::HandlerState state) const;
    void loadHandlerMap();
    Maliit::Plugins::InputMethodPlugin *activePlugin(Maliit::HandlerState state) const;
    void hideActivePlugins();
    void showActivePlugins();
    void ensureActivePluginsVisible(ShowInputMethodRequest request);

    /*!
     * This method is called when one of the handler map settings have changed
     * to synchronize the handlerToPluginConfs.
     * \param state (can be cast to Maliit::HandlerState) indicates which state of the
     * handler map is changed.
     */
    void _q_syncHandlerMap(int state);

    /*!
     * \brief This method is called when activeSubview is changed by settings or plugin.
     */
    void _q_setActiveSubView(const QString & /*subViewId*/, Maliit::HandlerState /*state*/);

    /*!
     * \brief Called in response to changed active on screen subview key change
     */
    void _q_onScreenSubViewChanged();

    QMap<QString, QString> availableSubViews(const QString &plugin,
                                             Maliit::HandlerState state
                                              = Maliit::OnScreen) const;
    QList<MImOnScreenPlugins::SubView> availablePluginsAndSubViews(Maliit::HandlerState state
                                                                    = Maliit::OnScreen) const;
    QString activeSubView(Maliit::HandlerState state) const;
    void setActivePlugin(const QString &pluginId, Maliit::HandlerState state);

    QString inputSourceName(Maliit::HandlerState source) const;

    MIMPluginManager *parent;
    QSharedPointer<MInputContextConnection> mICConnection;

    Plugins plugins;
    ActivePlugins activePlugins;
    QSet<MAbstractInputMethod *> targets;
    QList<MImPluginSettingsInfo> settings;

    QStringList blacklist;
    HandlerMap handlerToPlugin;

    QList<MImSettings *> handlerToPluginConfs;
    // All of these are deleted in the destructor and assigned partway through
    // MIMPluginManager's constructor, so an early return - or, as happened, code
    // reading one before its turn - hit an indeterminate pointer.
    MImSettings *localeInfo = nullptr;
    MImSettings *imAccessoryEnabledConf = nullptr;
    //! Overrides for hardware keyboard detection, so a device this gets
    //! wrong can be corrected without a rebuild.
    MImSettings *hwkbForcedConf = nullptr;
    MImSettings *hwkbKeypadConf = nullptr;
    MImSettings *hwkbLayoutConf = nullptr;
    //! What the active plugin says the attached keyboard's layout is; see
    //! MIMPluginManager::setHardwareKeyboardLayout().
    QString pluginKeyboardLayout;
    //! What the active plugin says is printed on the key faces; see
    //! MIMPluginManager::setHardwareKeyFaceDigits().
    QVariantMap pluginKeyFaceDigits;
    //! Whether the active plugin has the physical keyboard's Caps Lock on; see
    //! MIMPluginManager::setHardwareCapsLock().
    bool pluginCapsLock = false;
    //! The misspelling at the caret the active plugin reported, and its
    //! suggestions; see MIMPluginManager::setSpellingSuggestions().
    QString pluginSpellingWord;
    QStringList pluginSpellingSuggestions;
    bool pluginSpellingCanLearn = false;
    MImSettings *shutDownInterval = nullptr;
    MImSettings *isStaticService = nullptr;

    QTimer shutDownTimer;
    QString activeSubViewIdOnScreen;

    MIMPluginManagerAdaptor *adaptor;

    MIMPluginManager *q_ptr;

    bool visible;

    using InputSourceToNameMap = QMap<Maliit::HandlerState, QString>;
    InputSourceToNameMap inputSourceToNameMap;

    MAttributeExtensionId toolbarId;

    MImOnScreenPlugins onScreenPlugins;
    MImHwKeyboardTracker hwkbTracker;

    int lastOrientation;

    QScopedPointer<MAttributeExtensionManager> attributeExtensionManager;
    QScopedPointer<MSharedAttributeExtensionManager> sharedAttributeExtensionManager;

    QSharedPointer<Maliit::AbstractPlatform> m_platform;

    bool isClientConnected;
};

#endif
