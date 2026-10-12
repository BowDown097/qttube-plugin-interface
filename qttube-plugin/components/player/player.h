#pragma once
#include "qttube-plugin/components/settings/playersettings.h"
#include <QWidget>

namespace QtTubePlugin
{
    class Player : public QWidget
    {
        Q_OBJECT
    public:
        enum PlayerState
        {
            State_Unstarted = -1,
            State_Ended = 0,
            State_Playing = 1,
            State_Paused = 2,
            State_Buffering = 3,
            State_Cued = 5
        };

        explicit Player(PlayerSettings* settings, QWidget* parent = nullptr)
            : QWidget(parent), m_settings(settings) {}
        PlayerSettings* settings() const { return m_settings; }
    public slots:
        virtual void play(const QString& input, int progress) = 0;
        virtual void seek(int progress) = 0;
    private:
        PlayerSettings* m_settings;
    signals:
        void copyToClipboardRequested(const QString& text);
        void newState(QtTubePlugin::Player::PlayerState state);
        void progressChanged(qint64 progress, qint64 previousProgress);
        void switchVideoRequested(const QString& videoId);
    };
}
