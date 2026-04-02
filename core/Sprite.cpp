// ----------------------------------------------------------------
// From "Algorithms and Game Programming" in C++ by Alessandro Bria
// Copyright (C) 2024 Alessandro Bria (a.bria@unicas.it). 
// All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "Sprite.h"
#include <iostream>

using namespace agp;

Sprite::Sprite(SDL_Texture* spritesheet, const RectI& rect, PointF offset)
{
	_spritesheet = spritesheet;
	_rect = rect;
	_offset = offset / 16.f;
	_color = { 255, 255, 255, 255 }; // colore di default: bianco (nessun tint)

	if (!_rect.isValid())
		SDL_QueryTexture(spritesheet, nullptr, nullptr, &_rect.size.x, &_rect.size.y);
}

void Sprite::setColor(const SDL_Color& color)
{
	_color = color;
}

void Sprite::resetColor()
{
	setColor({ 255, 255, 255, 255 });
}

void Sprite::render(
	SDL_Renderer* renderer,
	const RectF& drawRect,
	Transform camera,
	const Point& pixelUnitSize,
	float angle,
	SDL_RendererFlip flip,
	bool fit)
{
	if (!_spritesheet) return;

	// Applica la tinta corrente prima di disegnare
	SDL_SetTextureColorMod(_spritesheet, _color.r, _color.g, _color.b);

	SDL_Rect srcRect = _rect.toSDL();
	SDL_FRect drawRect_sdl;

	RectF adjustedRect = drawRect;
	adjustedRect.pos.x += flip ? -_offset.x : _offset.x;
	adjustedRect.pos.y += _offset.y;

	// expand
	if (!fit)
	{
		// correct aspect ratio
		RectF correctedDrawRectAR = adjustedRect;
		correctedDrawRectAR.size.y = adjustedRect.size.x / _rect.aspectRatio();

		// correct scale mismatch (might be due to previous AR correction) 
		RectF pixelRect(0, 0, 1.0f / pixelUnitSize.x, 1.0f / pixelUnitSize.y);
		RectF scaledPixelRect(camera(pixelRect.tl()), camera(pixelRect.br()));
		RectF scaledCorrectedDrawRectAR(camera(correctedDrawRectAR.tl()), camera(correctedDrawRectAR.br()));
		Vec2Df scaleCorrection = (scaledCorrectedDrawRectAR.size / _rect.size) / scaledPixelRect.size;
		scaledCorrectedDrawRectAR.size /= scaleCorrection;

		// correct position
		RectF scaledDrawRect(camera(adjustedRect.tl()), camera(adjustedRect.br()));
		if (flip & SDL_FLIP_HORIZONTAL)
			scaledCorrectedDrawRectAR.pos.x -= scaledCorrectedDrawRectAR.size.x - scaledDrawRect.size.x;
		scaledCorrectedDrawRectAR.pos.y -= scaledCorrectedDrawRectAR.size.y - scaledDrawRect.size.y;

		drawRect_sdl = scaledCorrectedDrawRectAR.toSDLf();
	}
	else
	{
		drawRect_sdl = RectF(camera(adjustedRect.tl()), camera(adjustedRect.br())).toSDLf();
	}

	SDL_RenderCopyExF(renderer, _spritesheet, &srcRect, &drawRect_sdl, -angle, 0, flip);
}
