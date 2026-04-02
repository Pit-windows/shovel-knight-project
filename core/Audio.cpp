// ----------------------------------------------------------------
// From "Algorithms and Game Programming" in C++ by Alessandro Bria
// Copyright (C) 2024 Alessandro Bria (a.bria@unicas.it). 
// All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "Audio.h"
#include "SDL.h"
#include "fileUtils.h"
#include <iostream>

using namespace agp;

Audio::Audio()
{
	sound_volume = 64;
	music_volume = 64;
	if (SDL_Init(SDL_INIT_AUDIO))
		throw SDL_GetError();

	if(Mix_OpenAudio(MIX_DEFAULT_FREQUENCY, MIX_DEFAULT_FORMAT, MIX_DEFAULT_CHANNELS, 512))
		throw Mix_GetError();

	auto soundFiles = getFilesInDirectory(std::string(SOURCE_DIR) + "sounds");
	for (auto& f : soundFiles)
	{
		std::string name = getFileName(f, false);
		//printf("sound: \"%s\"\n", name.c_str());

		Mix_Chunk* chunk = Mix_LoadWAV((std::string(SOURCE_DIR) + "sounds/" + f).c_str());
		if (!chunk)
			std::cerr << Mix_GetError() << "\n";
		else
			_sounds[name] = chunk;
	}

	auto musicFiles = getFilesInDirectory(std::string(SOURCE_DIR) + "musics");
	for (auto& f : musicFiles)
	{
		std::string name = getFileName(f, false);
		//printf("music: \"%s\"\n", name.c_str());

		Mix_Music* music = Mix_LoadMUS((std::string(SOURCE_DIR) + "musics/" + f).c_str());
		if (!music)
			std::cerr << Mix_GetError() << "\n";
		else
			_musics[name] = music;
	}
}

Audio::~Audio()
{
	for (auto& entry : _musics)
		Mix_FreeMusic(entry.second);
	for (auto& entry : _sounds)
		Mix_FreeChunk(entry.second);

	Mix_CloseAudio();
}

void Audio::playSound(const std::string& id, int loops)
{
	if (_sounds.find(id) == _sounds.end())
	{
		std::cerr << "Cannot find sound \"" << id << "\"\n";
		return;
	}

	Mix_Volume(-1, sound_volume);
	Mix_PlayChannel(-1, _sounds[id], loops);
}

void Audio::playMusic(const std::string& id, int loops)
{
	if (_musics.find(id) == _musics.end())
	{
		std::cerr << "Cannot find music \"" << id << "\"\n";
		return;
	}

	Mix_VolumeMusic(music_volume);
	Mix_PlayMusic(_musics[id], loops);
}

void Audio::modSoundVol(bool increase)
{
	if (increase)
		sound_volume += 13;
	else
		sound_volume -= 13;

	if (sound_volume < 0)
		sound_volume = 0;
	if (sound_volume > 128)
		sound_volume = 128;
}

void Audio::modMusicVol(bool increase)
{
	if (increase)
		music_volume += 13;
	else
		music_volume -= 13;

	if (music_volume < 0)
		music_volume = 0;
	if (music_volume > 128)
		music_volume = 128;
}

void Audio::resumeMusic()
{
	Mix_VolumeMusic(music_volume);
	Mix_ResumeMusic();
}

void Audio::pauseMusic()
{
	Mix_PauseMusic();
}

void Audio::haltMusic()
{
	Mix_HaltMusic();
}