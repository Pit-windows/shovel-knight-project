#include "Knight.h"
#include "Scene.h"
#include "BreakableObject.h"
#include "SpriteFactory.h"
#include "AnimatedSprite.h"
#include "Gems.h"
#include "Audio.h"
using namespace agp;

BreakableBigBlock::BreakableBigBlock(Scene* scene, const RotatedRectF& rect, Sprite* sprite, int layer)
    : StaticObject(scene, rect, sprite, layer)
{
    _cols = std::round(_rect.size.x);
    _rows = std::round(_rect.size.y);
    _layer = 3;

    if (_cols == 2 && _rows == 3)
        _sprite = SpriteFactory::instance()->get("Block_3x2");
    else if (_cols == 8 && _rows == 3)
        _sprite = SpriteFactory::instance()->get("block_total");
    else if (_cols == 10 && _rows == 3)
        _sprite = SpriteFactory::instance()->get("Block_3x10");
    else if (_cols == 9 && _rows == 6)
        _sprite = SpriteFactory::instance()->get("Block_6x9");

    _fit = false;
}

bool BreakableBigBlock::collision(CollidableObject* other, bool began, Direction fromDir)
{
    if (!dynamic_cast<Shovel*>(other)) return false;

    _scene->schedule("hs_" + std::to_string(_rect.pos.x) + "_" + std::to_string(_rect.pos.y), 0.01f, [this]() {
        _sprite = nullptr;
        _compenetrable = true;
        });

    if (_destroying) return false;
    _destroying = true;
    Audio::instance()->playSound("shieldknight_block", 0);


    const float pieceWidth = _rect.size.x / _cols;
    const float pieceHeight = _rect.size.y / _rows;
    float startX = _rect.pos.x;
    float startY = _rect.pos.y;

    std::vector<std::vector<std::pair<int, int>>> destructionSets;
    std::vector<std::pair<int, int>> set1 = { {0,2}, {1,2}, {0,1}, {1,1} };
    std::vector<std::pair<int, int>> set2 = { {0,0}, {1,0} };
    std::vector<std::pair<int, int>> peitrosSet2 = { {0,4}, {1,4}, {0,5}, {1,5} };

    if (_cols == 9 && _rows == 6) {
        destructionSets.push_back(peitrosSet2);

        std::vector<std::pair<int, int>> phase2 = { {0,3}, {1,3} };
        for (int r = 3; r < _rows; r++) phase2.push_back({ 2, r });
        destructionSets.push_back(phase2);

        std::vector<std::pair<int, int>> phase3 = { {0,2}, {1,2}, {2,2} };
        for (int r = 2; r < _rows; r++) phase3.push_back({ 3, r });
        destructionSets.push_back(phase3);

        std::vector<std::pair<int, int>> phase4 = { {0,1}, {1,1}, {2,1}, {3,1} };
        for (int r = 1; r < _rows; r++) phase4.push_back({ 4, r });
        destructionSets.push_back(phase4);

        std::vector<std::pair<int, int>> phase5 = { {0,0}, {1,0}, {2,0}, {3,0}, {4,0} };
        for (int r = 0; r < _rows; r++) phase5.push_back({ 5, r });
        destructionSets.push_back(phase5);

        for (int c = 6; c < _cols; ++c) {
            std::vector<std::pair<int, int>> colSet;
            for (int r = 0; r < _rows; ++r)
                colSet.push_back({ c, r });
            destructionSets.push_back(colSet);
        }
    }
    else if (_cols == 2 && _rows == 3) {
        destructionSets.push_back(set1);
        destructionSets.push_back(set2);
    }
    else {
        if (_cols >= 2 && _rows >= 2) destructionSets.push_back(set1);

        if (_cols >= 3) {
            for (int r = 0; r < _rows; r++)
                set2.push_back({ 2, r });
            destructionSets.push_back(set2);
        }

        for (int c = 3; c < _cols; ++c) {
            std::vector<std::pair<int, int>> colSet;
            for (int r = 0; r < _rows; ++r)
                colSet.push_back({ c, r });
            destructionSets.push_back(colSet);
        }
    }

    Being_Destroyed = true;
    _scene->schedule("rb_" + std::to_string(_rect.pos.x) + "_" + std::to_string(_rect.pos.y), 1.8f, [this]() {
        _scene->killObject(this);
        Being_Destroyed = false;

        float gemSpacing = 1.0f;
        PointF center = _rect.center();

        new Gem(_scene, { center.x - gemSpacing / 2.f, center.y }, rand() % 5, 0.f, GemSpawnStyle::PopUp);
        new Gem(_scene, { center.x + gemSpacing / 2.f, center.y }, rand() % 5, 0.f, GemSpawnStyle::PopUp);
        });


    std::vector<std::vector<StaticObject*>> placedBlocksSets;
        for (const auto& blockSet : destructionSets) {
            std::vector<StaticObject*> placedBlocks;

            if (fromDir == Direction::LEFT || fromDir == Direction::RIGHT) {
                bool playerFromLeft = (fromDir == Direction::LEFT);
                for (const auto& coord : blockSet) {
                    int col = coord.first;
                    int row = coord.second;

                    float xPos = startX + (col * pieceWidth) + 0.5f;
                    float yPos = startY + (row * pieceHeight) + 0.5f;

                    Sprite* initialSprite = nullptr;

                    if (_rows == 6 && _cols == 9) {
                        if (row == 5 && col == 0) initialSprite = SpriteFactory::instance()->get("Block_6x9_3");
                        else if (col == 0) initialSprite = SpriteFactory::instance()->get("Block_6x9_2");
                        else if (row == 5) initialSprite = SpriteFactory::instance()->get("Block_6x9_4");
                        else initialSprite = SpriteFactory::instance()->get("Block_6x9_1");
                    }
                    else {
                        bool isLeftSide = (col == 0);
                        bool isRightSide = (col == _cols - 1);

                        if (!playerFromLeft) std::swap(isLeftSide, isRightSide); // Inverti se arriva da destra

                        if (row == 0 && isLeftSide) initialSprite = SpriteFactory::instance()->get("left_up");
                        else if (row == 1 && isLeftSide) initialSprite = SpriteFactory::instance()->get("left_center");
                        else if (row == 2 && isLeftSide) initialSprite = SpriteFactory::instance()->get("left_under");
                        else if (row == 0 && isRightSide) initialSprite = SpriteFactory::instance()->get("right_up");
                        else if (row == 1 && isRightSide) initialSprite = SpriteFactory::instance()->get("right_center");
                        else if (row == 2 && isRightSide) initialSprite = SpriteFactory::instance()->get("right_under");
                        else if (row == 0 && col > 0 && col < _cols - 1) initialSprite = SpriteFactory::instance()->get("row_1");
                        else if (row == 1 && col > 0 && col < _cols - 1) initialSprite = SpriteFactory::instance()->get("row_2");
                        else if (row == 2 && col > 0 && col < _cols - 1) initialSprite = SpriteFactory::instance()->get("row_3");
                    }

                    if (!initialSprite) continue;

                    StaticObject* newBlock = new StaticObject(_scene, { xPos, yPos, pieceWidth, pieceHeight }, initialSprite, _layer);
                    newBlock->setFit(false);
                    if (!playerFromLeft)
                        newBlock->setFlip(SDL_FLIP_HORIZONTAL);
                    _scene->newObject(newBlock);
                    placedBlocks.push_back(newBlock);
                }
            }

            placedBlocksSets.push_back(placedBlocks);
        }


    float delay = 0.05f;
    float delayBetweenSets = 2.0f / destructionSets.size();

    for (const auto& blockSet : placedBlocksSets) {
        _scene->schedule("d_" + std::to_string(static_cast<int>(delay * 100)), delay, [_scene = this->_scene, blockSet]() {
            for (auto* block : blockSet) {
                Audio::instance()->playSound("shieldknight_block_impact", 0);
                Sprite* destroyedSprite = SpriteFactory::instance()->get("block_destroyed_small");
                if (!destroyedSprite) continue;

                AnimatedSprite* animSprite = dynamic_cast<AnimatedSprite*>(destroyedSprite);
                if (!animSprite) continue;

                animSprite->setPaused(false);
                block->setSprite(animSprite);

                _scene->schedule("dp_" + std::to_string(block->rect().pos.x) + "_" + std::to_string(block->rect().pos.y),
                    animSprite->duration()*0.9f, [_scene, block]() {
                        _scene->killObject(block);
                        Audio::instance()->playSound("shield_block", 0);
                    });
                
            }
            });
        delay += delayBetweenSets;
       
    }

    return true;
}
