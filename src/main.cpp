#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(FPSPlayLayer, PlayLayer) {
    struct Fields {
        CCLabelBMFont* m_fpsLabel = nullptr;
        float m_accumTime = 0.0f;
        int m_frameCount = 0;
    };

    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects)) return false;

        auto winSize = CCDirector::sharedDirector()->getWinSize();

        auto label = CCLabelBMFont::create("FPS: --", "bigFont.fnt");
        label->setScale(0.45f);
        label->setAnchorPoint({0.0f, 1.0f});
        label->setPosition({10.0f, winSize.height - 10.0f});
        label->setOpacity(180);
        label->setID("frame-counter-label"_spr);

        this->addChild(label, 1000);
        m_fields->m_fpsLabel = label;

        this->schedule(schedule_selector(FPSPlayLayer::updateFPS));
        return true;
    }

    void updateFPS(float dt) {
        auto fields = m_fields.self();
        fields->m_accumTime += dt;
        fields->m_frameCount++;

        if (fields->m_accumTime >= 0.5f) {
            float fps = fields->m_frameCount / fields->m_accumTime;
            if (fields->m_fpsLabel) {
                fields->m_fpsLabel->setString(
                    fmt::format("FPS: {:.0f}", fps).c_str()
                );
            }
            fields->m_accumTime = 0.0f;
            fields->m_frameCount = 0;
        }
    }
};
