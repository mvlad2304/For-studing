#pragma once

#include "audio.h"

class Converter {
public:
	virtual ~Converter() = default;

	virtual void apply(Samples& samples,
		const std::vector<Samples>& inputTracks) const = 0;
	/*
	samples — текущая дорожка. Передаём её по ссылке, чтобы конвертер мог изменить сэмплы.
	inputTracks — исходные дорожки. mix будет брать отсюда вторую дорожку, а const позволяет только читать её.
	= 0 означает, что конкретный конвертер сам реализует apply. Например, MuteConverter заполнит часть samples нулями
	*/
};
