#include <stdio.h>
#include <stdlib.h>
#include <strings.h>
#include <stdint.h>
#include "engine.h"
#include "utils.h"
#include "game.h"
#include "inv.h"
#include "player.h"
#include "lang.h"

//initialize roomScript struct
void init_room_script()
{
    roomScript.active = false;
    roomScript.scriptAssigned = false;
    roomScript.type  = ROOM_SCRIPT_TYPE;
    roomScript.object = 0;
    roomScript.invObject = 0;
    roomScript.verb = 0;
    roomScript.step = 0;
    roomScript.lastStep = 0;
    roomScript.stepTime = 0;
    roomScript.hsX = 0;
    roomScript.hsY = 0;
}

//function to actor say something. Returns 1 when finished
int say_actor(char *message, tActorTalk *actorTalk)
{        
    if (!msg.msgActive)
    {
        //check message length
        ASSERT(strlen(message) <= MAX_MSG_LENGTH);
        
        //assign actor talk pointer
        msg.actorTalk = actorTalk;

        //Wrap text onto lines
        wrap_text(message, MAX_MSG_LINE_LENGTH, false);
        
        //copy message to structure
        strcpy(msg.msg, message);
    }
    
    //if not msg finished, set msg active
    if (!msg.msgFinished)
        msg.msgActive = true;

    //return finished state
    return msg.msgFinished;
}

//function to actor say something from script. Increments script step on finish
void script_say_actor(char *message, tActorTalk *actorTalk)
{
    if (say_actor(message, actorTalk))
    {
        roomScript.step++;
    }
}

//function to player say something. Returns 1 when finished
int say(char *message)
{
    return say_actor(message, &player.talk);
}

//function to player say something from script. Increments script step on finish
void script_say(char *message)
{
    if (say(message))
    {
        roomScript.step++;
    }
}

//function to wait on script. Increments script step on finish
void script_wait(int time)
{
    if (roomScript.stepTime > time)
    {
        //cursor.enabled = true;
        roomScript.step++;
    }
    else
    {
        //cursor.enabled = false;
    }
}

//function to move player and autoincrements script step
void script_move_player(int x, int y)
{
    //if player is not moving
    if (!is_player_moving())
    {
        if (player.prevState != player_st_moving )
        {
            //call move_player
            move_player(x, y, false);
        }
        else
        {
            //increment step when finish moving
            roomScript.step++;
        }
    }
}

//function to move player to target and autoincrements script step
void script_move_player_to_target()
{
    script_move_player(roomScript.hsX, roomScript.hsY);
}

//function to move player with no clip and autoincrements script step
void script_move_player_no_clip(int x, int y)
{
    //if player is not moving
    if (!is_player_moving())
    {
        if (player.prevState != player_st_moving )
        {
            //call move_player
            player.noclip = true;
            move_player(x, y, true);
        }
        else
        {
            //disable noclip
            player.noclip = false;
            //increment step when finish moving
            roomScript.step++;
        }
    }
}

//function to take and object (inactives the object, sets the game flag and adds object
//to inventory
void script_take_object(bool *objActive, enum gameFlags gameFlag, uint8_t invObjectNum)
{
    //set player state
    if (roomScript.hsY < fixtoi(player.y) - PLAYER_TAKE_UP_OFFSET)
        player.state = player_st_takingUp;
    else if (roomScript.hsY > fixtoi(player.y) + PLAYER_TAKE_LOW_OFFSET)
        player.state = player_st_takingLow;
    else
        player.state = player_st_taking;

    //deactivate room object
    if (objActive)
        *objActive = false;
    //set game flag
    set_game_flag(gameFlag);
    //add object to inventory
    inventory_add(invObjectNum);

    //plays take sound
    if ((rand() % 2) == 0)
        play_sound_rnd(sd_take);
    else
        play_sound_rnd(sd_take2);

    roomScript.step++;    
}

//function to remove object inventory and increment script
void script_remove_inv_object(int numObject)
{
    inventory_remove(numObject);
    //reset "use with" verb
    if (cursor.selectedVerb == USE_WITH)
        cursor.selectedVerb = USE;
    //reset "give x to" verb
    else if (cursor.selectedVerb == GIVE)
    {
        cursor.invObjName[0] = '\0';
        cursor.invObject = 0;
    }
    
    roomScript.step++;
}

//function to add object inventory and increment script
void script_add_inv_object(uint8_t numObject)
{
    inventory_add(numObject);
    roomScript.step++;
}

//function to combine 2 inventory items on new item
void script_combine_inv_object(uint8_t numObject1, uint8_t numObject2, uint8_t numObjectAdd)
{
    if (numObject1)
        inventory_remove(numObject1);
    if (numObject2)
        inventory_remove(numObject2);
    inventory_add(numObjectAdd);

    //clear cursor data
    cursor.invObjName[0] = '\0';
    cursor.invObject = 0;
    cursor.selectedVerb = USE;
    
    roomScript.step++;
}

//function to play animation and increments script step when finished (ignores mode)
void script_play_player_animation(int startFrame, int endFrame, int speed, uint8_t mode)
{
    player.state = player_st_animating;
    
    if (play_animation(&player.animation, startFrame, endFrame, speed, ANIM_ONCE))
    {
        roomScript.step++;
        player.state = player_st_idle;
    }
}

//function to change player state to take state
void script_player_take_state()
{
    static bool memTaking;

    if (player.state != player_st_taking && player.state != player_st_takingUp && player.state != player_st_takingLow)
    {
        if (!memTaking)
        {
            memTaking = true;
            if (roomScript.hsY < fixtoi(player.y) - PLAYER_TAKE_UP_OFFSET)
                player.state = player_st_takingUp;
            else if (roomScript.hsY > fixtoi(player.y) + PLAYER_TAKE_LOW_OFFSET)
                player.state = player_st_takingLow;
            else
                player.state = player_st_taking;
        }
        else
        {
            memTaking = false;
            roomScript.step++;
        }
    }
}

//plays room object animation if object is active. Increments script step when finished
void script_object_play_animation(tObject *object, uint8_t idleFrame, tAnimation *animation, int startFrame, int endFrame, int speed, uint8_t mode)
{
    //if object animation finish, inc script step
    if (object_play_animation(object, idleFrame, animation, startFrame, endFrame, speed, mode))
        roomScript.step++;
}

//function to play game sound and increment script step
void script_play_sound(int16_t soundId)
{
    play_sound(soundId);
    roomScript.step++;
}

//function to play game sound at random freq and increment script step
void script_play_sound_rnd(int16_t soundId)
{
    play_sound_rnd(soundId);
    roomScript.step++;
}

//function to play game sound and wait for finish
void script_play_sound_wait(int16_t soundId)
{
    if (sfx[SFX_ROOM_VOICE].finished)
    {
        if (sfx[SFX_ROOM_VOICE].sampleId == soundId)
        {
            roomScript.step++;
            sfx[SFX_ROOM_VOICE].finished = false;
        }
        else
            sfx[SFX_ROOM_VOICE].finished = false;
    }
    else if (!sfx[SFX_ROOM_VOICE].playing)
        sfx_play(soundId, SFX_ROOM_VOICE , false);
}

//function to set game flag
void set_game_flag(enum gameFlags flagNum)
{
    ASSERT(flagNum < (MAX_GAME_FLAGS * 8));
    SET_BIT(game.flags[flagNum / 8], flagNum % 8);
}

//function to clear game flag
void clear_game_flag(enum gameFlags flagNum)
{
    ASSERT(flagNum < (MAX_GAME_FLAGS * 8));
    CLEAR_BIT(game.flags[flagNum / 8], flagNum % 8);
}

//function to toggle game flag
void toggle_game_flag(enum gameFlags flagNum)
{
    ASSERT(flagNum < (MAX_GAME_FLAGS * 8));
    TOOGLE_BIT(game.flags[flagNum / 8], flagNum % 8);
}

//function to check game flag
bool is_game_flag(enum gameFlags flagNum)
{
    ASSERT(flagNum < (MAX_GAME_FLAGS * 8));
    return CHECK_BIT(game.flags[flagNum / 8], flagNum % 8);
}

//function to increment game var
void inc_game_var(enum gameVars varNum)
{
    ASSERT(varNum < MAX_GAME_VARS);
    game.vars[varNum]++;
}

//function to decrement game var
void dec_game_var(enum gameVars varNum)
{
    ASSERT(varNum < MAX_GAME_VARS);
    game.vars[varNum]--;
}

//function to set value to game var
void set_game_var(enum gameVars varNum, uint16_t value)
{
    ASSERT(varNum < MAX_GAME_VARS);
    game.vars[varNum] = value;
}

//function to get game var value
uint16_t get_game_var(enum gameVars varNum)
{
    return game.vars[varNum];
}

//function to change the actual room
void change_room(int roomNum)
{
    game.nextRoom = roomNum;
    end_script(); //this prevents script blocking if missing end_script on room code
}

//function to change the actual room and set player position on new room
void change_room_pos(int roomNum, int x, int y)
{
    game.room_pos_x = x;
    game.room_pos_y = y;
    change_room(roomNum);
}

//function to return the actual room
uint8_t get_actual_room()
{
    return game.actualRoom;
}

//function to set or reset room lights off
void set_room_light_off(bool turnOff)
{
    game.actualRoomLightOff = turnOff;
}

//function to get last room
uint16_t get_last_room()
{
    return game.lastRoom;
}

//function to do game fade out
void game_fade_out(uint8_t fadeSpeed)
{
    game.fadeIn = false;
    fade_out(fadeSpeed);
    game.fadeOut = true;
    game.fadeSpeed = fadeSpeed;
}

//function to do game fade in
void game_fade_in()
{
    if (game.fadeOut)
        game.fadeIn = true;
}

//function to perform default verb action when nothing is scripted
void default_verb_action(enum verbs roomVerb)
{
    static int lastRndNumber;
    int rndNumber;

    //get random number distinct to last
    do
    {
        rndNumber = rand() % NUM_RAND_ANSWERS;
    }
    while (rndNumber == lastRndNumber);
    lastRndNumber = rndNumber;

    switch(roomVerb)
    {
        case GO:
            move_player(cursor.x, cursor.y, false);
            break;
        case LOOK:
            switch (rndNumber)
            {
                case 0:
                    say(txt(ENGINE_SAY_NADA_DESTACABLE));
                break;
                case 1:
                    say(txt(ENGINE_SAY_NO_VEO_NADA));
                break;
                case 2:
                    say(txt(ENGINE_SAY_NADA_DE_ESPECIAL));
                break;
                case 3:
                    say(txt(ENGINE_SAY_NADA_INTERESANTE));
                break;
                case 4:
                    say(txt(ENGINE_SAY_SIN_INTERES));
                break;
                default:
                    say(txt(ENGINE_SAY_NO_HAY_NADA_QUE));
                    break;
            }
            break;
        case TAKE:
            switch (rndNumber)
            {
                case 0:
                    say(txt(ENGINE_SAY_NO_LO_NECESITO));
                    break;
                case 1:
                    say(txt(ENGINE_SAY_ESTA_BIEN_DONDE_ESTA));
                    break;
                case 2:
                    say(txt(ENGINE_SAY_TAMPOCO_VOY_A_LLENAR));
                    break;
                case 3:
                    say(txt(ENGINE_SAY_NO_QUIERO_LLEVARMELO));
                    break;
                case 4:
                    say(txt(ENGINE_SAY_MEJOR_QUE_NO));
                    break;
                default:
                    say(txt(ENGINE_SAY_NO_QUIERO_ACUMULAR_TRASTOS));
                    break;
            }
            break;
        case OPEN:
            switch (rndNumber)
            {
                case 0:
                    say(txt(ENGINE_SAY_ESTA_BIEN_COMO_ESTA));
                    break;
                case 1:
                    say(txt(ENGINE_SAY_NO_ES_PARA_ABRIR));
                    break;
                case 2:
                    say(txt(ENGINE_SAY_NO_ES_NECESARIO_ABRIRLO));
                    break;
                default:
                    say(txt(ENGINE_SAY_NO_HACE_FALTA_ABRIRLO));
                    break;
            }
            break;
        case CLOSE:
            switch (rndNumber)
            {
                case 0:
                    say(txt(ENGINE_SAY_ESTA_BIEN_COMO_ESTA));
                    break;
                case 1:
                    say(txt(ENGINE_SAY_NO_ES_PARA_CERRAR));
                    break;
                case 2:
                    say(txt(ENGINE_SAY_NO_ES_NECESARIO_CERRARLO));
                break;
                default:
                    say(txt(ENGINE_SAY_NO_HACE_FALTA_CERRARLO));
                    break;
            }
            break;
        case USE_WITH:
            switch (rndNumber)
            {
                case 0:
                    say(txt(ENGINE_SAY_NO_PARECE_QUE_FUNCIONE));
                    break;
                case 1:
                    say(txt(ENGINE_SAY_NO_VA_BIEN_JUNTAS));
                    break;
                case 2:
                    say(txt(ENGINE_SAY_NO_HACE_NADA));
                break;
                default:
                    say(txt(ENGINE_SAY_ESAS_COSAS_NO_COMBINAN));
                    break;
            }
            break;
        case GIVE:
            switch (rndNumber)
            {
                case 0:
                    say(txt(ENGINE_SAY_PREFIERO_QUEDARMELO));
                    break;
                case 1:
                    say(txt(ENGINE_SAY_MEJOR_ME_LO_GUARDO));
                    break;
                default:
                    say(txt(ENGINE_SAY_NO_LO_QUIERE));
                    break;
            }
            break;
        case TALK:
            switch (rndNumber)
            {
                case 0:
                    say(txt(ENGINE_SAY_NO_SE_SI_QUIERE));
                    break;
                case 1:
                    say(txt(ENGINE_SAY_MEJOR_ESTAR_CALLADO));
                    break;
                case 2:
                    say(txt(ENGINE_SAY_CREO_QUE_ESO_NO));
                    break;
                case 3:
                    say(txt(ENGINE_SAY_ME_HE_QUEDADO_SIN));
                    break;
                case 4:
                    say(txt(ENGINE_SAY_NO_CREO_QUE_CONTESTE));
                    break;
                case 5:
                    say(txt(ENGINE_SAY_LAS_COSAS_NO_HABLAN));
                    break;
                default:
                    say(txt(ENGINE_SAY_NO_TENGO_NADA_QUE));
                    break;
            }
            break;
        case MOVE:
            switch (rndNumber)
            {
                case 0:
                    say(txt(ENGINE_SAY_NO_NECESITO_MOVERLO));
                    break;
                case 1:
                    say(txt(ENGINE_SAY_ESTA_BIEN_ASI));
                    break;
                case 2:
                    say(txt(ENGINE_SAY_NO_ME_APETECE_MOVERLO));
                    break;
                case 3:
                    say(txt(ENGINE_SAY_NO_HACE_FALTA_MOVER));
                    break;
                case 4:
                    say(txt(ENGINE_SAY_ESTA_MEJOR_QUIETO));
                    break;
                case 5:
                    say(txt(ENGINE_SAY_NO));
                    break;    
                default:
                    say(txt(ENGINE_SAY_NO_CREO_QUE_SE));
                    break;
            }
            break;
        default:
            switch (rndNumber)
            {
                case 0:
                    say(txt(ENGINE_SAY_NO_ES_NECESARIO));
                    break;
                case 1:
                    say(txt(ENGINE_SAY_NO_TENGO_NADA_PROGRAMADO));
                    break;
                case 2:
                    say(txt(ENGINE_SAY_PREFIERO_QUE_NO));
                    break;
                case 3:
                    say(txt(ENGINE_SAY_NO_SE_QUE_PRETENDES));
                    break;
                case 4:
                    say(txt(ENGINE_SAY_CREO_QUE_ESO_NO_2));
                    break;
                default:
                    say(txt(ENGINE_SAY_TAMPOCO_TENGO_QUE_HACER));
                    break;
            }
            break;
    }
}

//actions when script begins
void begin_script()
{
    #ifdef DEBUGMODE
    if (!roomScript.scriptAssigned)
    {
        TRACE("Begin Script\n");
        TRACE("    Script Object:%i\n", roomScript.object);
        TRACE("    Script InvObject:%i\n", roomScript.invObject);
        TRACE("    Script Verb:%i\n", roomScript.verb);
        TRACE("    Script Type:%i\n", roomScript.type);
    }
    #endif

    cursor.enabled = false;
    roomScript.scriptAssigned = true;

    //reset player moving state to prevent skip move_player reach target
    if (player.state == player_st_moving)
    {
        player.state = player_st_idle;
        player.prevState = player_st_idle;
    }
}

//actions when script ends
void end_script()
{
    #ifdef DEBUGMODE
    if (roomScript.scriptAssigned)
    {
        TRACE("End Script\n");
    }
    #endif
    
    roomScript.object = 0;
    roomScript.invObject = 0;
    roomScript.verb = 0;
    roomScript.active = false;
    roomScript.scriptAssigned = false;
    roomScript.hsX = 0;
    roomScript.hsY = 0;
    roomScript.type = ROOM_SCRIPT_TYPE;

    cursor.enabled = true;
}

//starts room custom script
void start_script(uint16_t scriptNumber)
{
    //the custom scripts start always > 255 to avoid palette index collisions
    ASSERT(scriptNumber > 255);
    roomScript.object = scriptNumber;
    roomScript.type = ROOM_SCRIPT_TYPE;
    roomScript.active = true;
    roomScript.scriptAssigned = true;
    roomScript.step = 0;
    roomScript.stepTime = 0;

    #ifdef DEBUGMODE
        TRACE("Begin Script\n");
        TRACE("    Script Object:%i\n", roomScript.object);
        TRACE("    Script InvObject:%i\n", roomScript.invObject);
        TRACE("    Script Verb:%i\n", roomScript.verb);
        TRACE("    Script Type:%i\n", roomScript.type);
    #endif
}

//global debug vars function
void show_debug(char *varName, int var)
{
    #ifdef DEBUGMODE
    if (debug.showDebugInfo)
    {
        if (debug.numVars < DEBUG_MAX_VARS)
        {
            strcpy(debug.varName[debug.numVars], varName);
            debug.var[debug.numVars] = var;
            debug.numVars++;
        }
    }
    #endif
}

//function to set position of player(without moving)
void set_player_position(int x, int y)
{
    player.x = itofix(x);
    player.y = itofix(y);
}

//function to move the player
void move_player(int x, int y, bool noclip)
{
    //set the flag and positions
    player.state = player_st_moving;
    player.moveFast = cursor.dblClick;
    player.destX = x;
    player.destY = y;

    if (x < fixtoi(player.x))
        change_player_dir(DIR_LEFT);
    else
        change_player_dir(DIR_RIGHT);
}

//function to move the player to pointer target
void move_player_to_target()
{
    //move the player to the roomScript pointed
    move_player(roomScript.hsX, roomScript.hsY, false);
}

//function to return if player is moving
bool is_player_moving()
{
    return player.state == player_st_moving;
}

//function to change the direction of player
void change_player_dir(uint8_t dir)
{
    player.lookDir = dir;
}

//function to change player state to take state without script step inc
void player_take_state()
{
    if (roomScript.hsY < fixtoi(player.y) - PLAYER_TAKE_UP_OFFSET)
        player.state = player_st_takingUp;
    else if (roomScript.hsY > fixtoi(player.y) + PLAYER_TAKE_LOW_OFFSET)
        player.state = player_st_takingLow;
    else
        player.state = player_st_taking;
}

//function to play player animation
void play_player_animation(int startFrame, int endFrame, int speed, uint8_t mode)
{
    player.state = player_st_animating;
    play_animation(&player.animation, startFrame, endFrame, speed, mode);
}

//function to stop player animation
void stop_player_animation()
{
    player.state = player_st_idle;
}

//function to get x player position
int get_player_pos_x()
{
    return fixtoi(player.x);
}

//function to get y player position
int get_player_pos_y()
{
    return fixtoi(player.y);
}

//plays room object animation if object is active. Returns true when finished on ONCE mode
bool object_play_animation(tObject *object, uint8_t idleFrame, tAnimation *animation, int startFrame, int endFrame, int speed, uint8_t mode)
{
    bool finished = false;
    
    //if object is active
    if (object->active)
        //plays parameter animation
        finished = play_animation(&animation[object->animationId - 1], startFrame, endFrame, speed, mode);
    else
        //sets idle frame
        animation[object->animationId - 1].frame = idleFrame;

    //sets object idImage to current animation frame
    object->objId = animation[object->animationId - 1].frame;

    return finished;
}

//position object on player position
void object_pos_on_player(tObject *object)
{
    object->x = fixtoi(player.x);
    object->y = fixtoi(player.y);
}

//starts a dialog and increments script step
void script_start_dialog(uint8_t dialogId)
{
    //change game state to dialog
    game.state = DIALOG_STATE;

    //initialize dialog data
    dialog_init();
    dialog.node = 1;
    dialog.active = true;
    dialog.state = DIALOG_ST_SELECT;
    dialog.dialogId = dialogId;

    //end script
    end_script();
}

//function to set the next dialog node and increments script step
void script_next_dialog_node()
{
    dialog.node = dialog.lineDestNode[dialog.selLine - 1];
    dialog.state = DIALOG_ST_SELECT;
    dialog.selLine = 0;

    //continue script
    roomScript.step++;
}

//function to add line of dialog
void dialog_add(char *textLine, uint8_t destNode)
{
    ASSERT(strlen(textLine) <= MAX_DIALOG_LINE_LENGTH);
    ASSERT(dialog.nodeNumLines < NUM_MAX_DIALOG_LINES);
    
    dialog.nodeNumLines++;

    replace_unicode_str(textLine);
    
    strcpy(dialog.lineText[dialog.nodeNumLines-1], textLine);
    dialog.lineDestNode[dialog.nodeNumLines-1] = destNode;
}

//function to jump to a specified dialog node and line
void dialog_jump(uint8_t node, uint8_t selLine, uint8_t destNode)
{
    dialog.node = node;
    dialog.selLine = selLine;
    dialog.lineDestNode[dialog.selLine - 1] = destNode;
}

//function to stop a dialog
void stop_dialog()
{
    dialog_init();
    game.state = PLAYING_STATE;    
}

//function to play game global sound
void play_sound(int16_t soundId)
{
    sfx_play(soundId, SFX_ROOM_VOICE , false);
}

//function to play game global sound with random frecuency mod
void play_sound_rnd(uint16_t soundId)
{
    sfx_play(soundId, SFX_ROOM_VOICE , true);
}

//function to stop sound
void stop_sound()
{
    sfx[SFX_ROOM_VOICE].stop = true;
}

//function to pause sound
void pause_sound()
{
    sfx[SFX_ROOM_VOICE].pause = true;
}

//function to resume sound
void resume_sound()
{
    sfx[SFX_ROOM_VOICE].pause = false;
}
