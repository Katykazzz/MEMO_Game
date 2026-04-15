#include"LevelConfig.hpp"
LevelConfig getLevelConfig(int level) {
	LevelConfig config;
	switch (level) {
	case 1: {
		config.rows = 4;
		config.cols = 4;
		config.maxLives = -1;
		config.turnTime = 0;
		config.penaltyTime = 0;
		config.maxHints = 3;
		break;
	}
	case 2: {
		config.rows = 6;
		config.cols = 6;
		config.maxLives = 10;
		config.turnTime = 30.0f;
		config.penaltyTime = 2;
		config.maxHints = 2;
		break;
	}
	case 3: {
		config.rows = 8;
		config.cols = 8;
		config.maxLives = 5;
		config.turnTime = 15.0f;
		config.penaltyTime = 3;
		config.maxHints = 1;
		break;
	}
	default: {
		config.rows = 4;
		config.cols = 4;
		config.maxLives = -1;
		config.turnTime = 0;
		config.penaltyTime = 0;
		config.maxHints = 3;
		break;
	}
	}
	return config;
}