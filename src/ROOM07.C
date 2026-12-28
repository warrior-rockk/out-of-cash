/*
=========================================================
 Room Number:   07
 Room Name:     07_scienceRoom
=========================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "engine.h"
#include "room07.h"
#include "lang.h"

//Funtion to return the name of hotspot by color code
void r07_get_hotspot_name(uint8_t colorCode, char *s)
{
    //check the object
    switch(colorCode)
    {
        case r07_door:
                strcpy(s, txt(R07_STR_PUERTA));
            break;
        case r07_blackBoard:
                strcpy(s, txt(R07_STR_PIZARRA));
            break;
        case r07_notes:
                strcpy(s, txt(R07_STR_APUNTES));
            break;
        case r07_brain:
            if (!is_game_flag(GOT_BRAIN_FLAG))
                strcpy(s, txt(R07_STR_CEREBRO));
            else
                strcpy(s, "");
            break;
        case r07_washer1:
                strcpy(s, txt(R07_STR_PICA));
            break;
        case r07_testTube:
                strcpy(s, txt(R07_STR_PROBETAS));
            break;
        case r07_sheets:
                strcpy(s, txt(R07_STR_HOJAS));
            break;
        case r07_washer2:
                strcpy(s, txt(R07_STR_PICA));
            break;
        case r07_glass:
                strcpy(s, txt(R07_STR_VASO));
            break;
        case r07_knife:
            if (!is_game_flag(GOT_KNIFE_FLAG))
                strcpy(s, txt(R07_STR_BISTURI));
            else
                strcpy(s, "");
            break;
        case r07_labMaterial:
                strcpy(s, txt(R07_STR_MATERIAL_LABORATORIO));
            break;
        default:
            strcpy(s, "");
    }
}

//function to return default hotspot verb
enum verbs r07_get_default_hotspot_verb(uint8_t colorCode)
{
    //check the object
    switch(colorCode)
    {
        case r07_door:
            return GO;
            break;
        case r07_blackBoard:
            return LOOK;
            break;
        case r07_notes:
            return LOOK;
            break;
        case r07_brain:
            return LOOK;
            break;
        case r07_washer1:
            return LOOK;
            break;
        case r07_testTube:
            return LOOK;
            break;
        case r07_sheets:
            return LOOK;
            break;
        case r07_washer2:
            return LOOK;
            break;
        case r07_glass:
            return LOOK;
            break;
        case r07_knife:
            return LOOK;
            break;
        case r07_labMaterial:
            return LOOK;
            break;
        default:
            return LOOK;
    }
}

//function to return room object info
tObject* r07_get_object_info(uint8_t numObject)
{
    if (numObject < R07_ROOM_NUM_OBJS)
        return &r07_object[numObject];
    else
        return NULL;
}

//function to init room
void r07_room_init()
{
    change_player_dir(DIR_RIGHT);

    if (is_game_flag(SCIENCE_DOOR_OPEN_FLAG))
        start_script(R07_DOOR_CLOSE_SCRIPT);
        
    game_fade_in();
}

//global funcion to update room
void r07_room_update()
{
    //update room objects
    r07_update_room_objects();

    //update dialog line selection
    r07_update_dialog_selection();
    
    //update room script
    r07_update_room_script();
}

//update room objects
void r07_update_room_objects()
{
    r07_object[R07_KNIFE_OBJ_ID].active = !is_game_flag(GOT_KNIFE_FLAG);
    r07_object[R07_BRAIN_OBJ_ID].active = !is_game_flag(GOT_BRAIN_FLAG);
    r07_object[R07_DOOR_OBJ_ID].active  =  is_game_flag(SCIENCE_DOOR_OPEN_FLAG);
}

//update dialog selection
void r07_update_dialog_selection()
{

}

//update room script
void r07_update_room_script()
{
//if script active is room script type
    if (roomScript.active && roomScript.type == ROOM_SCRIPT_TYPE)
    {
        //sequence actions
        switch (roomScript.object)
        {
            case r07_door:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R07_SAY_ES_LA_PUERTA_QUE));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                    case GO:
                    case USE:
                    case OPEN:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_move_player_to_target();
                            break;
                            case 1:
                                play_sound_rnd(sd_doorOpen);
                                roomScript.step++;
                            break;
                            case 2:
                                set_game_flag(SCIENCE_DOOR_OPEN_FLAG);
                                roomScript.hsY = get_player_pos_y();
                                script_player_take_state();
                            break;
                            default:
                                change_room_pos(SCHOOL_ROOM_NUM, 428, 84);
                                end_script();
                            break;
                        }
                    break;
                }
                break;            
            case r07_blackBoard:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R07_SAY_CREO_QUE_EN_ESA));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;                    
                }
                break;            
            case r07_notes:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R07_SAY_APUNTES_SOBRE_ALGUNA_CLASE));
                                break;
                            default:
                                script_say(txt(R07_SAY_AL_MENOS_LA_LETRA));
                                end_script();
                                break;
                        }
                    break;                    
                }
                break;            
            case r07_brain:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R07_SAY_UN_CEREBRO_HUMANO_FLOTANDO));
                                break;
                            case 1:
                                script_say(txt(R07_SAY_TRISTE_ANALOGIA_DE_LA));
                                break;
                            case 2:
                                script_wait(10);
                                break;
                            default:
                                script_say(txt(R07_SAY_LO_LEI_EN_UNA));
                                end_script();
                                break;
                        }
                    break;
                    case TAKE:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_move_player_to_target();
                                break;
                            case 1:
                                script_take_object(&r07_object[R07_BRAIN_OBJ_ID].active, GOT_BRAIN_FLAG, id_brain);
                                break;
                            case 2:
                                script_say(txt(R07_SAY_BUAJJ));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                }
                break;            
            case r07_washer1:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R07_SAY_AUN_SE_PUEDE_OLER));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;                    
                }
                break;            
            case r07_testTube:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R07_SAY_SIEMPRE_HE_SENTIDO_FASCINACI));
                                break;
                            default:
                                script_say(txt(R07_SAY_CREO_QUE_VIENE_DE));
                                end_script();
                                break;
                        }
                    break;                    
                }
                break;            
            case r07_sheets:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R07_SAY_HOJAS_Y_HOJAS_LLENADAS));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;                    
                }
                break;            
            case r07_washer2:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R07_SAY_ESTA_PICA_ESTA_IMPOLUTA));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;                    
                }
                break;            
            case r07_glass:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R07_SAY_UNA_MATRAZ_DE_LABORATORIO));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;                    
                }
                break;            
            case r07_knife:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R07_SAY_ESTE_BISTURI_ESTA_MUY));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                    case TAKE:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_move_player(231, 110);
                                break;
                            case 1:
                                script_take_object(&r07_object[R07_KNIFE_OBJ_ID].active, GOT_KNIFE_FLAG, id_knife);
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                }
                break;            
            case r07_labMaterial:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R07_SAY_MATERIAL_DIVERSO_DE_LABORATO));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;                    
                }
                break;            
             case R07_DOOR_CLOSE_SCRIPT:
                switch(roomScript.step)
                {
                    case 0:
                        change_player_dir(DIR_LEFT);
                        script_wait(1);
                    break;
                    case 1:
                        roomScript.hsY = get_player_pos_y();
                        script_player_take_state();
                    break;
                    case 2:
                        play_sound_rnd(sd_doorClose);
                        clear_game_flag(SCIENCE_DOOR_OPEN_FLAG);
                        roomScript.step++;
                    break;
                    default:
                        change_player_dir(DIR_RIGHT);
                        end_script();
                    break;
                }
            break;
        }
    }
}
