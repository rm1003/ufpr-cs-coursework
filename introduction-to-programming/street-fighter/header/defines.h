#ifndef DEFINES_H
#define DEFINES_H

// Screen infos
// =+=+=+=+=+=+=+=+=+=+=+=+=+=+=+
#define X_SCREEN 1280
#define Y_SCREEN 720

#define FIGHTER_IMAGE_X0_SIZE 86
#define FIGHTER_IMAGE_Y0_SIZE 50
#define FIGHTER_IMAGE_X1_SIZE 280
#define FIGHTER_IMAGE_Y1_SIZE 390
#define FIGHTER_NAME_X0_SIZE 86
#define FIGHTER_NAME_Y0_SIZE 450
#define FIGHTER_NAME_X1_SIZE 280
#define FIGHTER_NAME_Y1_SIZE 65

#define RECTANGLE_COLLISION_PIXELS 2.5
#define CHOISE_FIGHTER_X 112.0
#define CHOISE_FIGHTER_Y 156.0
#define CHOISE_FIGHTER_X_DESTINATION 452.0
#define CHOISE_FIGHTER_Y_DESTINATION 380.0
#define CHOISE_FIGHTER_X_DISTANCE 132.0
#define CHOISE_FIGHTER_Y_DISTANCE 166.0

#define FONT_DISTANCE 60

#define FONT_SIZE 62
#define FONT_MAX_X 452
#define FONT_MAX_Y 205

#define SCENE_BITMAP_X0_SIZE 320
#define SCENE_BITMAP_Y0_SIZE 50
#define SCENE_BITMAP_X1_SIZE 640
#define SCENE_BITMAP_Y1_SIZE 360

#define CHOISE_SCENE_X 178.0
#define CHOISE_SCENE_Y 100.0
#define CHOISE_SCENE_X_DESTINATION 331.0
#define CHOISE_SCENE_Y_DESTINATION 480.0
#define CHOISE_SCENE_X_DISTANCE 220.0
#define CHOISE_SCENE_Y_DISTANCE 120.0
// =+=+=+=+=+=+=+=+=+=+=+=+=+=+=+

// Frames per second
// =+=+=+=+=+=+=+=+=+=+=+=+=+=+=+
#define FPS 1.0 / 30.0
#define FRAMES 30
#define CROUCH_FRAME 4
// =+=+=+=+=+=+=+=+=+=+=+=+=+=+=+

// FADE EFFECT
// =+=+=+=+=+=+=+=+=+=+=+=+=+=+=+
#define FADE 0.0001
#define SPEED_FADE 0.03
// =+=+=+=+=+=+=+=+=+=+=+=+=+=+=+


// Player Movimentation
// =+=+=+=+=+=+=+=+=+=+=+=+=+=+=+
#define PLAYER_STEP 19
#define GRAVIDADE 10 // 10
#define JUMP_LIMIT 170
#define JUMP_SPEED 11 // 11
#define JUMP_FRAME 21
#define JUMP_COLLISION 5
// =+=+=+=+=+=+=+=+=+=+=+=+=+=+=+


// Fighters
// =+=+=+=+=+=+=+=+=+=+=+=+=+=+=+
#define QTD_FIGHTERS 5
#define QTD_SPRITES 12
#define FIGHTER_MULTIPLICATOR 3
#define FIGHTER_QTD_ATTACKS 6
#define FIGHTER_ATTACK_POSITION_INIT 6

// Fighter BALROG positions
// -------------------------------------------------------
#define BALROG_QTD_SPRITES 12
#define BALROG_QTD_MAX_SPRITES 6
#define BALROG_INIT_TAM_X 45
#define BALROG_INIT_TAM_Y 93

#define IDLE_BALROG 0
#define IDLE_BALROG_SPRITES 4
#define WALK_BALROG 1
#define WALK_BALROG_SPRITES 4
#define JUMP_BALROG 2
#define JUMP_BALROG_SPRITES 6
#define CROUCH_BALROG 3
#define CROUCH_BALROG_SPRITES 2
#define BLOCK_BALROG 4
#define BLOCK_BALROG_SPRITES 2
#define HIT_BALROG 5
#define HIT_BALROG_SPRITES 2
#define PUNCH_LOW_BALROG 6
#define PUNCH_LOW_BALROG_SPRITES 3
#define PUNCH_MID_BALROG 7
#define PUNCH_MID_BALROG_SPRITES 5
#define PUNCH_HIGH_BALROG 8
#define PUNCH_HIGH_BALROG_SPRITES 5
#define KICK_LOW_BALROG 9
#define KICK_LOW_BALROG_SPRITES 5
#define KICK_MID_BALROG 10
#define KICK_MID_BALROG_SPRITES 5
#define KICK_HIGH_BALROG 11
#define KICK_HIGH_BALROG_SPRITES 5
// -------------------------------------------------------

// Fighter CHUNLI positions
// -------------------------------------------------------
#define CHUNLI_QTD_SPRITES 12
#define CHUNLI_QTD_MAX_SPRITES 8
#define CHUNLI_INIT_TAM_X 46
#define CHUNLI_INIT_TAM_Y 77

#define IDLE_CHUNLI 0
#define IDLE_CHUNLI_SPRITES 4
#define WALK_CHUNLI 1
#define WALK_CHUNLI_SPRITES 8
#define JUMP_CHUNLI 2
#define JUMP_CHUNLI_SPRITES 4
#define CROUCH_CHUNLI 3
#define CROUCH_CHUNLI_SPRITES 2
#define BLOCK_CHUNLI 4
#define BLOCK_CHUNLI_SPRITES 2
#define HIT_CHUNLI 5
#define HIT_CHUNLI_SPRITES 2
#define PUNCH_LOW_CHUNLI 6
#define PUNCH_LOW_CHUNLI_SPRITES 3
#define PUNCH_MID_CHUNLI 7
#define PUNCH_MID_CHUNLI_SPRITES 5
#define PUNCH_HIGH_CHUNLI 8
#define PUNCH_HIGH_CHUNLI_SPRITES 5
#define KICK_LOW_CHUNLI 9
#define KICK_LOW_CHUNLI_SPRITES 5
#define KICK_MID_CHUNLI 10
#define KICK_MID_CHUNLI_SPRITES 5
#define KICK_HIGH_CHUNLI 11
#define KICK_HIGH_CHUNLI_SPRITES 5
// -------------------------------------------------------

// Fighter FEILONG positions
// -------------------------------------------------------
#define FEILONG_QTD_SPRITES 12
#define FEILONG_QTD_MAX_SPRITES 10
#define FEILONG_INIT_TAM_X 49
#define FEILONG_INIT_TAM_Y 81

#define IDLE_FEILONG 0
#define IDLE_FEILONG_SPRITES 10
#define WALK_FEILONG 1
#define WALK_FEILONG_SPRITES 5
#define JUMP_FEILONG 2
#define JUMP_FEILONG_SPRITES 6
#define CROUCH_FEILONG 3
#define CROUCH_FEILONG_SPRITES 2
#define BLOCK_FEILONG 4
#define BLOCK_FEILONG_SPRITES 2
#define HIT_FEILONG 5
#define HIT_FEILONG_SPRITES 2
#define PUNCH_LOW_FEILONG 6
#define PUNCH_LOW_FEILONG_SPRITES 3
#define PUNCH_MID_FEILONG 7
#define PUNCH_MID_FEILONG_SPRITES 5
#define PUNCH_HIGH_FEILONG 8
#define PUNCH_HIGH_FEILONG_SPRITES 5
#define KICK_LOW_FEILONG 9
#define KICK_LOW_FEILONG_SPRITES 5
#define KICK_MID_FEILONG 10
#define KICK_MID_FEILONG_SPRITES 5
#define KICK_HIGH_FEILONG 11
#define KICK_HIGH_FEILONG_SPRITES 5
// -------------------------------------------------------

// Fighter KEN positions
// -------------------------------------------------------
#define KEN_QTD_SPRITES 12
#define KEN_QTD_MAX_SPRITES 7
#define KEN_INIT_TAM_X 43
#define KEN_INIT_TAM_Y 81

#define IDLE_KEN 0
#define IDLE_KEN_SPRITES 4
#define WALK_KEN 1
#define WALK_KEN_SPRITES 5
#define JUMP_KEN 2
#define JUMP_KEN_SPRITES 7
#define CROUCH_KEN 3
#define CROUCH_KEN_SPRITES 2
#define BLOCK_KEN 4
#define BLOCK_KEN_SPRITES 2
#define HIT_KEN 5
#define HIT_KEN_SPRITES 2
#define PUNCH_LOW_KEN 6
#define PUNCH_LOW_KEN_SPRITES 3
#define PUNCH_MID_KEN 7
#define PUNCH_MID_KEN_SPRITES 5
#define PUNCH_HIGH_KEN 8
#define PUNCH_HIGH_KEN_SPRITES 5
#define KICK_LOW_KEN 9
#define KICK_LOW_KEN_SPRITES 5
#define KICK_MID_KEN 10
#define KICK_MID_KEN_SPRITES 5
#define KICK_HIGH_KEN 11
#define KICK_HIGH_KEN_SPRITES 5
// -------------------------------------------------------


// Fighter RYU positions
// -------------------------------------------------------
#define RYU_QTD_SPRITES 12
#define RYU_QTD_MAX_SPRITES 7
#define RYU_INIT_TAM_X 43
#define RYU_INIT_TAM_Y 81

#define IDLE_RYU 0
#define IDLE_RYU_SPRITES 4
#define WALK_RYU 1
#define WALK_RYU_SPRITES 5
#define JUMP_RYU 2
#define JUMP_RYU_SPRITES 7
#define CROUCH_RYU 3
#define CROUCH_RYU_SPRITES 2
#define BLOCK_RYU 4
#define BLOCK_RYU_SPRITES 2
#define HIT_RYU 5
#define HIT_RYU_SPRITES 2
#define PUNCH_LOW_RYU 6
#define PUNCH_LOW_RYU_SPRITES 3
#define PUNCH_MID_RYU 7
#define PUNCH_MID_RYU_SPRITES 5
#define PUNCH_HIGH_RYU 8
#define PUNCH_HIGH_RYU_SPRITES 5
#define KICK_LOW_RYU 9
#define KICK_LOW_RYU_SPRITES 5
#define KICK_MID_RYU 10
#define KICK_MID_RYU_SPRITES 5
#define KICK_HIGH_RYU 11
#define KICK_HIGH_RYU_SPRITES 5
// -------------------------------------------------------
// =+=+=+=+=+=+=+=+=+=+=+=+=+=+=+

// Gameplay defines
// =+=+=+=+=+=+=+=+=+=+=+=+=+=+=+
#define ERROR -1
#define CLOSE -2
#define QTD_MAPS 5
#define INIT_POSITION_X 100
#define INIT_POSITION_Y 645

#define HURTBOX_DIFF 20
#define HURTBOX_DIFF_D2 10

#define LOW_PUNCH_FRAMES 15
#define LOW_PUNCH_FRAMES_D3 5
#define MID_PUNCH_FRAMES 20
#define MID_PUNCH_FRAMES_D3 4
#define HIGH_PUNCH_FRAMES 25
#define HIGH_PUNCH_FRAMES_D3 5

#define LOW_KICK_FRAMES 15
#define LOW_KICK_FRAMES_D3 3
#define MID_KICK_FRAMES 20
#define MID_KICK_FRAMES_D3 4
#define HIGH_KICK_FRAMES 25
#define HIGH_KICK_FRAMES_D3 5

#define HIT_LOW_FRAMES 6
#define HIT_MID_FRAMES 8
#define HIT_HIGH_FRAMES 10

#define LOW_DAMAGE 20
#define MID_DAMAGE 30
#define HIGH_DAMAGE 40

#define INIT_LIFE 430
#define INIT_LIFE_X_POSITION 20
#define INIT_LIFE_Y_POSITION 20
#define INIT_LIFE_Y_SIZE 40
#define INIT_LIFE_X_EDGE 15
#define INIT_LIFE_Y_EDGE 15
#define INIT_LIFE_X_EDGE_SIZE 440
#define INIT_LIFE_Y_EDGE_SIZE 50
#define WINS_CIRCLE_X 550
#define WINS_CIRCLE_Y 40
#define WINS_CIRCLE_R 20
#define WINS_CIRCLE_DISTANCE 5
// =+=+=+=+=+=+=+=+=+=+=+=+=+=+=+

// States
// =+=+=+=+=+=+=+=+=+=+=+=+=+=+=+
typedef enum {
    STATE_IDLE,
    STATE_WALKING,
    STATE_JUMPING,
    STATE_CROUCHING,
    STATE_BLOCKING,
    STATE_HIT,
    STATE_LOW_PUNCH,
    STATE_MID_PUNCH,
    STATE_HIGH_PUNCH,
    STATE_LOW_KICK,
    STATE_MID_KICK,
    STATE_HIGH_KICK
} PlayerState;
// =+=+=+=+=+=+=+=+=+=+=+=+=+=+=+

// Hitbox Position
// =+=+=+=+=+=+=+=+=+=+=+=+=+=+=+
typedef enum {
    HITBOX_LOW,
    HITBOX_MID,
    HITBOX_HIGH
} Hitbox;
// =+=+=+=+=+=+=+=+=+=+=+=+=+=+=+

#endif /* defines.h */