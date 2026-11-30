#pragma once

#include "audio.h"
#include "config.h"

#include <vector>

Samples processAudio(
	const std::vector<Samples>& inputTracks,
	const std::vector<ConfigCommand>& commands);
/*
inputTracks — сэмплы всех исходных файлов.
commands — команды, которые уже разобрала функция readConfig
Возвращаемое значение Samples — итоговая дорожка после обработки.
*/
