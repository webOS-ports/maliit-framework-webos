/* * This file is part of Maliit framework *
 *
 * Copyright (C) 2010 Nokia Corporation and/or its subsidiary(-ies).
 * All rights reserved.
 *
 * Copyright (C) 2015-2021 LG Electronics, Inc.
 *
 * Contact: maliit-discuss@lists.maliit.org
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License version 2.1 as published by the Free Software Foundation
 * and appearing in the file LICENSE.LGPL included in the packaging
 * of this file.
 */

#ifndef MABSTRACTINPUTMETHODHOST_H
#define MABSTRACTINPUTMETHODHOST_H

#include <QRect>
#include <QVariantMap>
#include <QObject>
#include <QPixmap>
#include <QVariant>
#include <QKeySequence>

#include <maliit/namespace.h>

class QString;
class QRegion;
class QKeyEvent;

class MImPluginDescription;
class MImSubViewDescription;
class MAbstractInputMethodHostPrivate;

namespace Maliit {
namespace Plugins {
    class AbstractPluginSetting;
}
}

/*! \ingroup maliitserver
 * \brief Provides an interface for input method instances to connect to the environment.
 *
 * MAbstractInputMethodHost provides methods MAbstractInputMethod instances can use
 * for interacting with the application that is using input method services and
 * the input method framework state itself.
 *
 * \note this is not meant to be derived by the input method framework users;
 * the concrete implementations are provided by the framework.
 */
class MAbstractInputMethodHost: public QObject
{
    Q_OBJECT

public:
    explicit MAbstractInputMethodHost(QObject *parent = nullptr);
    virtual ~MAbstractInputMethodHost();

    /*!
     * \brief returns content type for focused widget if output parameter valid is true,
     * value matches enum M::TextContentType
     */
    virtual int contentType(bool &valid) = 0;

    /*!
     * \brief returns enter key type for focused widget if output parameter valid is true,
     * value matches enum M::enterKeyType
     */
    virtual int enterKeyType(bool &valid) = 0;

    /*!
     * \brief returns input method correction hint if output parameter valid is true.
     */
    virtual bool correctionEnabled(bool &valid) = 0;

    /*!
     * \brief returns input method word prediction hint if output parameter valid is true.
     */
    virtual bool predictionEnabled(bool &valid) = 0;

    /*!
     * \brief returns input method auto-capitalization hint if output parameter valid is true.
     */
    virtual bool autoCapitalizationEnabled(bool &valid) = 0;

    /*!
     * \brief returns whether the focused field will accept an on-screen
     * keyboard, if output parameter valid is true.
     *
     * A field that has a keypad of its own -- a dialer, a PIN pad -- needs the
     * input method to know about it, for the content type and so that a
     * physical keyboard's keys are redirected here, while wanting nothing
     * drawn on screen. Those two used to be the same thing: the platform input
     * context activates the text model when a field takes focus, and
     * activation is what puts the keys up.
     *
     * Not pure, and true by default: an input method host that predates this,
     * or a field that says nothing, behaves exactly as it always has.
     */
    virtual bool onScreenKeyboardAllowed(bool &valid) { valid = false; return true; }

    /*!
     * \brief get surrounding text and cursor position information
     */
    virtual bool surroundingText(QString &text, int &cursorPosition) = 0;

    /*!
     * \brief returns true if there is selecting text
     */
    virtual bool hasSelection(bool &valid) = 0;

    /*!
     * \brief get input method mode
     */
    virtual int inputMethodMode(bool &valid) = 0;

    /*!
     * \brief get preedit rectangle
     */
    virtual QRect preeditRectangle(bool &valid) = 0;

    /*!
     * \brief get cursor rectangle
     */
    virtual QRect cursorRectangle(bool &valid) = 0;

    /*!
     * \brief returns the position of the selection anchor.
     *
     * This may be less or greater than cursor position, depending on which side of selection
     * the cursor is. If there is no selection, it returns the same as cursor position.
     */
    virtual int anchorPosition(bool &valid) = 0;

    /*!
     * \brief true if text input is being made hidden, e.g. with password fields
     */
    virtual bool hiddenText(bool &valid);

    /*!
     * \brief returns the selecting text
     */
    virtual QString selection(bool &valid) = 0;

     /*!
     * \brief get surrounding text and cursor position information
     */
    virtual bool maxTextLength(int &maxTextLength) = 0;

     /*!
     * \brief get placeholer text
     */
    virtual bool platformData(QString &pattern) = 0;

    /*!
     * \brief Registers a window in server.
     *
     * Should be called for every QWindow created by plugin before calling
     * create on it. Note that this function set some flags on the window, so be
     * careful to not reset them by accident.
     */
    virtual void registerWindow (QWindow *window,
                                 Maliit::Position position) = 0;

    /*!
     * \brief returns a pixmap that needs to be drawn as the background of the
     *        input method. Pixmap contains the application's window contents.
     */
    QPixmap background() const;

Q_SIGNALS:
    //! This signal is emitted when input method plugins are loaded or unloaded
    void pluginsChanged();

public Q_SLOTS:
    /*!
     * \brief Updates pre-edit string in the application widget
     *
     * \param string    The new pre-edit string
     * \param preeditFormats Selects visual stylings for each part of preedit
     * \param replacementStart The position at which characters are to be replaced relative
     *  from the start of the preedit string.
     * \param replacementLength The number of characters to be replaced in the preedit string.
     * \param cursorPos The cursur position inside preedit
     */
    virtual void sendPreeditString(const QString &string,
                                   const QList<Maliit::PreeditTextFormat> &preeditFormats,
                                   int replacementStart = 0,
                                   int replacementLength = 0,
                                   int cursorPos = -1) = 0;

    /*!
     * \brief Updates commit string in the application widget, and set cursor position.
     *
     * \param string    The string to be committed
     * \param replaceStart The position at which characters are to be replaced relative
     *  from the start of the preedit string.
     * \param replaceLength The number of characters to be replaced in the preedit string.
     * \param cursorPos The cursor position to be set. the cursorPos is the position relative
     *  to commit string start. Negative values are used as commit string end position.
     *  Cursor position is applied AFTER committing text. This means the position might be
     *  different than intended because of active validators etc.
     */
    virtual void sendCommitString(const QString &string, int replaceStart = 0,
                                  int replaceLength = 0, int cursorPos = -1) = 0;

    /*!
     * \brief Sends key event to the application
     *
     * This method is used to deliver the key event to active widget.
     * A \a MInputMethodState::keyPress or \a MInputMethodState::keyRelease
     * event is also emitted. Depending on the value of \a requestType
     * parameter, a Qt::KeyEvent and/or a signal is emitted.
     * \param keyEvent The event to send
     * \param signalOnly only the signal should be emitted.
     */
    virtual void sendKeyEvent(const QKeyEvent &keyEvent,
                              Maliit::EventRequestType requestType
                               = Maliit::EventRequestBoth) = 0;

    /*!
     * \brief Notifies about hiding initiated by the input method.
     */
    virtual void notifyImInitiatedHiding() = 0;

    /*!
     * \brief calls actions like "copy" or "paste" on the focused text entry.
     *
     * \param action The action to call
     * \param sequence The fall-back key sequence when action is not available
     */
    virtual void invokeAction(const QString &action,
                              const QKeySequence &sequence) = 0;

    /*!
     * \brief Set if the input method wants to process all raw key events
     * from hardware keyboard (via \a processKeyEvent calls).
     */
    virtual void setRedirectKeys(bool enabled) = 0;

    /*!
     * \brief Set detectable autorepeat for X on/off
     *
     * Detectable autorepeat means that instead of press, release, press, release, press,
     * release... sequence of key events you get press, press, press, release key events
     * when a key is repeated.  The setting is X client specific.  This is intended to be
     * used when key event redirection is enabled with \a setRedirectKeys.
     */
    virtual void setDetectableAutoRepeat(bool enabled) = 0;

    /*!
     * \brief set global correction option enable/disable
     */
    virtual void setGlobalCorrectionEnabled(bool enabled) = 0;

    /*!
     * Asks environment to change active plugin according to \a direction.
     */
    virtual void switchPlugin(Maliit::SwitchDirection direction) = 0;

    /*!
     * Asks environment to change active plugin to specified one.
     * \param pluginName Name for plugin which will be activated
     */
    virtual void switchPlugin(const QString &pluginName) = 0;

    /*!
     * Reserves screen area for input method. Mouse events on top of this
     * area do not fall through to the application
     *
     * \param region the new region
     * \param window window for which region applies. If zero, first registered window is used.
     */
    virtual void setScreenRegion(const QRegion &region, QWindow *window = nullptr) = 0;

    /*!
     * Sets part of the screen area covered by the input method that
     * should be avoided by the application receiving input in order not to be
     * obscured.
     *
     * For now this region must be so simple that its bounding box can be
     * effectively used as the avoidance area.
     *
     * \param region the new region
     * \param window window for which input method area applies. If zero, first registered window is used.
     */
    virtual void setInputMethodArea(const QRegion &region, QWindow *window = nullptr) = 0;

    /*!
     *\brief Sets selection text from \a start with \a length in the application widget.
     */
    virtual void setSelection(int start, int length) = 0;

    /*!
     * \brief Locks application orientation.
     *
     * \deprecated Not implemented
     */
    virtual void setOrientationAngleLocked(bool lock) = 0;

public:
    /*!
     * \brief Return information about loaded input method plugins which could work in specified \a state.
     *
     * \sa MImPluginDesription
     */
    virtual QList<MImPluginDescription> pluginDescriptions(Maliit::HandlerState state) const = 0;

    /*!
     * \brief returns the current cursor position within the preedit region
     */
    virtual int preeditClickPos(bool &valid) const { Q_UNUSED(valid); return 0; }

    /*!
     * \brief Return information about enabled subviews which are neighbors
     * (previous and next) of current active subview.
     *
     * Previous subview is described by first list item, next
     * subview is defined by last list item.
     * Returned list is empty if there is exactly one enabled subview.
     *
     * \sa MImSubViewDescription
     */
    virtual QList<MImSubViewDescription> surroundingSubViewDescriptions(Maliit::HandlerState state) const;

    /*!
     * \brief Sets current input method language.
     * \param language ICU format locale ID string
     *
     * This can be used as a hint to determine text direction in input fields, for example.
     */
    virtual void setLanguage(const QString &language);

    /*!
     * \brief Register a new plugin setting
     * \param key name for the entry
     * \param type value type
     * \param attributes attribute map, the same used in SettingsEntry
     *
     * Returns an object (owned by the plugin) that can be used to manipulate the setting entry.
     *
     * \sa Maliit::SettingEntryAttributes
     * \sa Maliit::SettingsEntry
     */
    virtual Maliit::Plugins::AbstractPluginSetting *registerPluginSetting(const QString &key,
                                                                          const QString &description,
                                                                          Maliit::SettingEntryType type,
                                                                          const QVariantMap &attributes) = 0;

    /*!
     * \brief Get instance ID starting from 0.
     */
    virtual int instanceId() const = 0;

    /*!
     * \brief Get base appId.
     */
    virtual QString appId() const = 0;

    /*!
     * \brief Get serviceName of current instance.
     */
    virtual QString serviceName() const = 0;

    /*!
     * \brief Asks for the on-screen keyboard to be forced on, or lets the
     * hardware decide again.
     *
     * The same switch the shell's system menu drives, offered to the plugin so
     * that the two cannot disagree. A plugin that lets the user put the keys
     * away while a physical keyboard is attached has to release the force here
     * rather than remember the dismissal privately: the menu reads this state,
     * so a private flag would leave the toggle still saying "on" and the user
     * would have to switch it off and back on to get the keys returned.
     *
     * Not pure, and a no-op by default: a host that has no notion of a hardware
     * keyboard has nothing to force.
     */
    virtual void setOnScreenKeyboardForced(bool forced) { Q_UNUSED(forced); }

    /*!
     * \brief Tells the framework the layout printed on the attached keyboard.
     *
     * QWERTY, QWERTZ, AZERTY and the two localised variants legacy named, or
     * empty for "not stated". Offered to the plugin because the plugin is what
     * identifies the keyboard: it matches the input device's name against its own
     * profiles, and on a phone sold with several keyboards - the BlackBerry KEY2 -
     * the name is the only thing that tells them apart. The device's own
     * declaration covers the keyboards no profile matches.
     *
     * Not pure, and a no-op by default: a host with no notion of a hardware
     * keyboard has no layout to be told about.
     */
    virtual void setHardwareKeyboardLayout(const QString &layout) { Q_UNUSED(layout); }

    /*!
     * \brief Tells the framework the digits printed on the keyboard's key faces.
     *
     * Reported onward for the things that take digits without an input method at
     * all - the lock screen's PIN pad is the shell's own QML, running inside the
     * compositor, so no plugin ever sees its keys. Offered by the plugin because
     * the plugin is what identified the keyboard and holds its key map.
     *
     * Keyed by evdev scancode as a string, since it crosses a JSON boundary.
     */
    virtual void setHardwareKeyFaceDigits(const QVariantMap &digits) { Q_UNUSED(digits); }

    /*! \brief Says which word at the caret is misspelled, and what could replace it.
     *
     * Offered by the plugin, which holds the dictionary: the shell shows the
     * suggestions where the user tapped, and the input method service applies the
     * one chosen. \a word is empty, and \a suggestions with it, when the caret is
     * not in a misspelled word. \a canLearn says the word may be added to the
     * user dictionary - it is a misspelling, not a word the keyboard itself
     * replaced - which is what the shell's "+" is for.
     */
    virtual void setSpellingSuggestions(const QString &word, const QStringList &suggestions,
                                        bool canLearn)
    { Q_UNUSED(word); Q_UNUSED(suggestions); Q_UNUSED(canLearn); }

    /*!
     * Declared last so that the slots of everything above stay where they
     * were for plugins built against an older header.
     *
     * \brief returns whether the focused field asked for lowercase, from
     * Qt::ImhPreferLowercase, if output parameter valid is true.
     *
     * Auto-capitalisation is opt-in on the wire, so a field that turned it off
     * and one that never mentioned it look the same; an input method that
     * capitalises where nothing was said needs this to leave a field alone
     * that asked for lowercase, a terminal for one.
     *
     * Not pure, and false by default: an input method host that predates
     * this, or a field that says nothing, behaves exactly as it always has.
     */
    virtual bool lowercasePreferred(bool &valid) { valid = false; return false; }

    /*!
     * \brief Tells the framework whether the physical keyboard's Caps Lock is on.
     *
     * A physical keyboard has no Shift key on the screen to light up, and a
     * phone's has no lamp of its own, so the shell shows the lock in its status
     * bar. Offered by the plugin because on these keyboards the lock is the
     * plugin's own - Shift tapped twice - and not a modifier the compositor
     * knows about.
     *
     * After lowercasePreferred() for the reason given there. Not pure, and a
     * no-op by default.
     */
    virtual void setHardwareCapsLock(bool locked) { Q_UNUSED(locked); }

private:
    Q_DISABLE_COPY(MAbstractInputMethodHost)
    Q_DECLARE_PRIVATE(MAbstractInputMethodHost)

    MAbstractInputMethodHostPrivate *d;
};

#endif

