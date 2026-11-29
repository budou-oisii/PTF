#include <Geode/Geode.hpp>
#include <Geode/binding/GJEffectManager.hpp>
#include <Geode/binding/GJBaseGameLayer.hpp>
#include <Geode/binding/LabelGameObject.hpp>
#include <Geode/binding/PlayLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>

#include <cmath>
#include <cstdint>
#include <iomanip>
#include <sstream>
#include <string>

using namespace geode::prelude;

namespace {
    unsigned int getDecimalPlaces() {
        const auto value = Mod::get()->getSettingValue<int64_t>("decimal-places");
        return value == 3 ? 3U : 2U;
    }

    std::string formatTime(double timeValue, bool showDecimals, unsigned int decimalPlaces) {
        if (!std::isfinite(timeValue)) {
            return showDecimals ? (decimalPlaces == 3 ? "0.000" : "0.00") : "0";
        }

        const bool negative = timeValue < 0.0;
        const unsigned int digits = showDecimals ? decimalPlaces : 0U;
        const std::uint64_t unitsPerSecond = digits == 3 ? 1000ULL : (digits == 2 ? 100ULL : 1ULL);
        const auto totalUnits = static_cast<std::uint64_t>(
            std::llround(std::fabs(timeValue) * static_cast<double>(unitsPerSecond))
        );

        const std::uint64_t totalSeconds = digits == 0 ? totalUnits : totalUnits / unitsPerSecond;
        const std::uint64_t fraction = digits == 0 ? 0ULL : totalUnits % unitsPerSecond;
        const std::uint64_t hours = totalSeconds / 3600ULL;
        const std::uint64_t minutes = (totalSeconds / 60ULL) % 60ULL;
        const std::uint64_t seconds = totalSeconds % 60ULL;

        std::ostringstream output;
        if (negative) {
            output << '-';
        }

        if (hours > 0) {
            output << hours << ':'
                   << std::setfill('0') << std::setw(2) << minutes << ':'
                   << std::setw(2) << seconds;
        }
        else if (totalSeconds >= 60) {
            output << (totalSeconds / 60ULL) << ':'
                   << std::setfill('0') << std::setw(2) << seconds;
        }
        else {
            output << totalSeconds;
        }

        if (digits > 0) {
            output << '.' << std::setfill('0') << std::setw(static_cast<int>(digits)) << fraction;
        }

        return output.str();
    }

    void updateCounter(LabelGameObject* counter, double seconds, unsigned int decimalPlaces) {
        if (!counter || !counter->m_isActivated || !counter->m_label) {
            return;
        }

        const auto formatted = formatTime(seconds, !counter->m_showSecondsOnly, decimalPlaces);
        counter->m_label->setString(formatted.c_str());
    }

    // MainTime Counter Labels are stored in m_labelObjects[-1].
    void updateMainTimeCounters(PlayLayer* layer, double elapsedSeconds, unsigned int decimalPlaces) {
        if (!layer) {
            return;
        }

        const auto it = layer->m_labelObjects.find(-1);
        if (it == layer->m_labelObjects.end()) {
            return;
        }

        for (auto* counter : it->second) {
            updateCounter(counter, elapsedSeconds, decimalPlaces);
        }
    }

    // Time-trigger Counter Labels are stored separately in m_timeLabelObjects.
    // Each one uses its own Time ID value, not the level's MainTime value.
    void updateTimeIDCounters(PlayLayer* layer, unsigned int decimalPlaces) {
        if (!layer || !layer->m_effectManager) {
            return;
        }

        for (auto& entry : layer->m_timeLabelObjects) {
            const double timeValue = layer->m_effectManager->timeForItem(entry.first);
            for (auto* counter : entry.second) {
                updateCounter(counter, timeValue, decimalPlaces);
            }
        }
    }

    void updateCounterLabels(PlayLayer* layer) {
        if (!layer || !layer->m_isPlatformer) {
            return;
        }

        const unsigned int decimalPlaces = getDecimalPlaces();
        const double elapsedSeconds = static_cast<double>(layer->getPlayTimerMilli()) / 1000.0;

        updateMainTimeCounters(layer, elapsedSeconds, decimalPlaces);
        updateTimeIDCounters(layer, decimalPlaces);
    }
}

class $modify(YRCPlatformerTimerFormat, PlayLayer) {
    // This is the callback used by GJBaseGameLayer::updatePlatformerTime
    // to update the timer displayed in the top HUD (m_percentageLabel).
    void updateTimeLabel(int seconds, int centiseconds, bool decimals) {
        PlayLayer::updateTimeLabel(seconds, centiseconds, decimals);

        if (!this->m_isPlatformer || !this->m_percentageLabel ||
            !this->m_percentageLabel->isVisible()) {
            return;
        }

        const unsigned int decimalPlaces = getDecimalPlaces();
        const double elapsedSeconds = static_cast<double>(this->getPlayTimerMilli()) / 1000.0;
        const auto formatted = formatTime(elapsedSeconds, decimals, decimalPlaces);
        this->m_percentageLabel->setString(formatted.c_str());
    }

    // Apply Counter Label formatting after the game's own update has finished,
    // so its queued-label pass cannot overwrite the formatted value.
    void update(float dt) {
        PlayLayer::update(dt);
        updateCounterLabels(this);
    }
};