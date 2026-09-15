#include <Geode/modify/PlayerObject.hpp>
#include "Manager.hpp"

#define isEnabled Manager::get()->enabled
#define hideInNormalMode Manager::get()->hideInNormalMode
#define autoPracticeMode Manager::get()->autoPracticeMode
#define checkpointDelay Manager::get()->checkpointDelay

using namespace geode::prelude;

class $modify(MyPlayerObject, PlayerObject) {
	struct Fields {
		bool canCheckpointNow = false;
		double yearningLastCheckpointTime = 0.0;
	};
	bool isFlyingAndYearning() {
		return m_isShip || m_isBird || m_isDart || m_isSwing;
	}
	void resetYearnfulCheckpointTimer() {
		m_fields->yearningLastCheckpointTime = 0.0;
	}
	void hitGround(GameObject* object, bool unknown) {
		PlayerObject::hitGround(object, unknown);
		if (!m_gameLayer || m_gameLayer->m_isEditor || !isEnabled || m_isDead || !this->isVanillaPlayer()) return MyPlayerObject::resetYearnfulCheckpointTimer();
		PlayLayer* playLayer = static_cast<PlayLayer*>(m_gameLayer);
		if (playLayer->m_isPracticeMode || playLayer->m_isTestMode || !m_fields->canCheckpointNow || this != playLayer->m_player1 || this->isFlyingAndYearning() || m_isSpider) return;
		CheckpointObject* checkpoint = playLayer->markCheckpoint();
		if (hideInNormalMode && checkpoint) checkpoint->m_physicalCheckpointObject->setVisible(false);
		m_fields->canCheckpointNow = false;
	}
	void incrementJumps() {
		PlayerObject::incrementJumps();
		if (!m_gameLayer || m_gameLayer->m_isEditor || !isEnabled || m_isDead || !this->isVanillaPlayer()) return MyPlayerObject::resetYearnfulCheckpointTimer();
		PlayLayer* playLayer = static_cast<PlayLayer*>(m_gameLayer);
		if (playLayer->m_isPracticeMode || playLayer->m_isTestMode || m_fields->canCheckpointNow || this != playLayer->m_player1 || this->isFlyingAndYearning() || m_isSpider) return;
		m_fields->canCheckpointNow = true;
	}
	void playerDestroyed(bool otherPlayer) {
		PlayerObject::playerDestroyed(otherPlayer);
		if (!m_gameLayer || m_gameLayer->m_isEditor || !isEnabled || !this->isVanillaPlayer()) return MyPlayerObject::resetYearnfulCheckpointTimer();
		PlayLayer* playLayer = static_cast<PlayLayer*>(m_gameLayer);
		if (playLayer->m_isPracticeMode || playLayer->m_isTestMode) return;
		if (!autoPracticeMode && playLayer->m_checkpointArray && playLayer->m_checkpointArray->count() > 0) {
			Manager::get()->isFromPlayerObjectHook = true;
			playLayer->removeAllCheckpoints();
			return;
		}
		if (autoPracticeMode) Manager::get()->shouldSwitchToPracticeMode = true;
	}
	void update(float dt) {
		PlayerObject::update(dt);
		if (!m_gameLayer || m_gameLayer->m_isEditor || !isEnabled || m_isDead || !this->isVanillaPlayer()) return MyPlayerObject::resetYearnfulCheckpointTimer();
		PlayLayer* playLayer = static_cast<PlayLayer*>(m_gameLayer);
		if (playLayer->m_isPracticeMode || playLayer->m_isTestMode || (this != playLayer->m_player1 && this != playLayer->m_player2) || (!this->isFlyingAndYearning() && !m_isSpider)) return;
		m_fields->yearningLastCheckpointTime += dt;
		if (m_fields->yearningLastCheckpointTime < (checkpointDelay * 10)) return;
		CheckpointObject* checkpoint = playLayer->markCheckpoint();
		if (hideInNormalMode && checkpoint) checkpoint->m_physicalCheckpointObject->setVisible(false);
		m_fields->yearningLastCheckpointTime = 0.0;
	}
};

$on_mod(Loaded) {
	Manager::loadStuff();
}
