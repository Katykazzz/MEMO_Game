#ifndef LEVEL_CONFIG_HPP
#define LEVEL_CONFIG_HPP
struct LevelConfig {
	int rows;
	int cols;
	int maxLives;
	float turnTime;
	int penaltyTime;
	int maxHints;
	float memoryTime;
};
LevelConfig getLevelConfig(int level);
#endif;