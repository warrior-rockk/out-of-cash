/*
=========================================================
 Room Number:   03
 Room Name:     03_bathroom
=========================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "engine.h"
#include "room03.h"
#include "lang.h"

//Funtion to return the name of hotspot by color code
void r03_get_hotspot_name(uint8_t colorCode, char *s)
{
    //check the object
    switch(colorCode)
    {
        case r03_gel:
            if (r03_object[R03_GEL_OBJ_ID].active)
            {
                strcpy(s, txt(R03_STR_GEL));
                break;
            }
            else
                strcpy(s, "");
            //break;
        case r03_closet:
                strcpy(s, txt(R03_STR_ARMARIO));
            break;
        case r03_washbowl:
                strcpy(s, txt(R03_STR_LAVABO));
            break;
        case r03_mirror:
                strcpy(s, txt(R03_STR_ESPEJO));
            break;
        case r03_towel:
                strcpy(s, txt(R03_STR_TOALLA));
            break;
        case r03_bathMat:
            if (r03_object[R03_BATHMAT_OBJ_ID].active)
                strcpy(s, txt(R03_STR_ALFOMBRILLA));
            else
                strcpy(s, "");
            break;
        case r03_switch:
                strcpy(s, txt(R03_STR_INTERRUPTOR));
            break;
        case r03_door:
                strcpy(s, txt(R03_STR_PUERTA));
            break;
        default:
            strcpy(s, "");
    }
}

//function to return default hotspot verb
enum verbs r03_get_default_hotspot_verb(uint8_t colorCode)
{
    //check the object
    switch(colorCode)
    {
        case r03_gel:
            if (r03_object[R03_GEL_OBJ_ID].active)
            {
                return LOOK;
                break;
            }
        case r03_closet:
            if (is_game_flag(BATH_CLOSET_OPEN_FLAG))
                return GO;
            else
                return OPEN;
            break;
        case r03_washbowl:
            return USE;
            break;
        case r03_mirror:
            return LOOK;
            break;
        case r03_towel:
            return LOOK;
            break;
        case r03_bathMat:
            return LOOK;
            break;
        case r03_switch:
            return USE;
            break;
        case r03_door:
            if (is_game_flag(BATH_DOOR_OPEN_FLAG))
                return CLOSE;
            else
                return OPEN;
            break;
        default:
            return LOOK;
    }
}

//function to return room object info
tObject* r03_get_object_info(uint8_t numObject)
{
    if (numObject < R03_ROOM_NUM_OBJS)
        return &r03_object[numObject];
    else
        return NULL;
}

//function to init room
void r03_room_init()
{
    set_room_light_off(is_game_flag(BATH_LIGHT_OFF_FLAG));
        
    game_fade_in();
}

//global funcion to update room
void r03_room_update()
{
    //update room objects
    r03_update_room_objects();

    //update dialog line selection
    r03_update_dialog_selection();
    
    //update room script
    r03_update_room_script();
}

//update room objects
void r03_update_room_objects()
{
    r03_object[R03_GEL_OBJ_ID].active = is_game_flag(BATH_CLOSET_OPEN_FLAG) && !is_game_flag(GOT_GEL_FLAG) && !is_game_flag(BATH_LIGHT_OFF_FLAG);
    r03_object[R03_BATHCLOSETOPEN_OBJ_ID].active = is_game_flag(BATH_CLOSET_OPEN_FLAG) && !is_game_flag(BATH_LIGHT_OFF_FLAG);
    r03_object[R03_BATHDOOROPEN_OBJ_ID].active = is_game_flag(BATH_DOOR_OPEN_FLAG);
    r03_object[R03_BATHMAT_OBJ_ID].active = !is_game_flag(GOT_BATH_MAT_FLAG) && !is_game_flag(BATH_LIGHT_OFF_FLAG);
    r03_object[R03_BATH_OBJ_ID].active = !is_game_flag(BATH_LIGHT_OFF_FLAG);
}

//update dialog selection
void r03_update_dialog_selection()
{

}

//update room script
void r03_update_room_script()
{
//if script active is room script type
    if (roomScript.active && roomScript.type == ROOM_SCRIPT_TYPE)
    {
        //sequence actions
        switch (roomScript.object)
        {
            case r03_gel:
                if (is_game_flag(BATH_CLOSET_OPEN_FLAG) && !is_game_flag(GOT_GEL_FLAG))
                {
                    switch(roomScript.verb)
                    {
                        case LOOK:
                            switch (roomScript.step)
                            {
                                case 0:
                                    begin_script();
                                    script_say(txt(R03_SAY_UN_BOTE_DE_GEL));
                                    break;
                                case 1:
                                    script_say(txt(R03_SAY_PARECE_MUY_VISCOSO));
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
                                    script_move_player_to_target();
                                    break;
                                case 1:
                                    script_take_object(&r03_object[R03_GEL_OBJ_ID].active, GOT_GEL_FLAG, id_gel);
                                default:
                                    end_script();
                                    break;
                            }
                        break;
                    }
                    break;
                }
            case r03_closet:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R03_SAY_EL_CLASICO_ARMARIO_DEL));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                    case OPEN:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                if (is_game_flag(BATH_CLOSET_OPEN_FLAG))
                                {
                                    script_say(txt(R03_SAY_YA_ESTA_ABIERTO));
                                    end_script();
                                }
                                else                                
                                    script_move_player(148, 71);
                                break;
                            case 1:
                                change_player_dir(DIR_RIGHT);
                                script_play_sound(sd_closetOpen);
                            break;
                            case 2:
                                script_player_take_state();
                            break;
                            case 3:
                                set_game_flag(BATH_CLOSET_OPEN_FLAG);
                                end_script();
                            default:
                                end_script();
                                break;
                        }
                    break;
                    case CLOSE:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                if (!is_game_flag(BATH_CLOSET_OPEN_FLAG))
                                {
                                    script_say(txt(R03_SAY_YA_ESTA_CERRADO));
                                    end_script();
                                }
                                else                                
                                    script_move_player_to_target();

                                break;
                            case 1:
                                script_play_sound(sd_closetClose);
                            break;
                            case 2:
                                script_player_take_state();
                            break;
                            case 3:
                                clear_game_flag(BATH_CLOSET_OPEN_FLAG);
                                end_script();
                            default:
                                end_script();
                                break;
                        }
                    break;
                }
                break;            
            case r03_washbowl:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R03_SAY_NO_OLVIDEN_LAVARSE_LAS));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                    case OPEN:
                    case USE:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R03_SAY_NO_TENGO_LAS_MANOS));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                    case USE_WITH:
                        switch (roomScript.invObject)
                        {
                            case id_oat:
                                switch (roomScript.step)
                                {
                                    case 0:
                                        begin_script();
                                        script_say(txt(R03_SAY_NO_DEBERIA_MOJAR_LOS));
                                        break;
                                    default:
                                        script_say(txt(R03_SAY_DEBERIA_USAR_ALGO_MAS));
                                        end_script();
                                        break;
                                }
                            break;
                        }
                    break;
                }
                break;            
            case r03_mirror:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                if (!is_game_flag(BATH_MIRROR_MSG_FLAG))
                                {
                                    set_game_flag(BATH_MIRROR_MSG_FLAG);
                                    inc_game_var(MIRROR_MSG_COUNT_VAR);
                                }
                                switch (get_game_var(MIRROR_MSG_COUNT_VAR))
                                {
                                    case 1:
                                        script_say(txt(R03_SAY_EL_PROGRAMADOR_DEL_JUEGO));
                                        break;
                                    case 2:
                                        script_say(txt(R03_SAY_OTRO_ESPEJO_CON_REFLEJO));
                                        break;
                                    case 3:
                                        script_say(txt(R03_SAY_CON_LO_POCO_QUE));
                                        break;
                                }
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;                    
                }
                break;            
            case r03_towel:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R03_SAY_ESTA_TOALLA_LLEVA_EN));
                                break;
                            case 1:
                                script_say(txt(R03_SAY_DEBERIAMOS_PENSAR_EN_LAVARLA));
                            default:
                                end_script();
                                break;
                        }
                    break;                    
                }
                break;
            case r03_bathMat:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R03_SAY_LA_ALFOMBRILLA_PARA_SECARTE));
                                break;
                            case 1:
                                script_say(txt(R03_SAY_TAMBIEN_ES_UN_NIDO));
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
                                script_move_player_to_target();
                                break;
                            case 1:
                                script_take_object(&r03_object[R03_BATHMAT_OBJ_ID].active, GOT_BATH_MAT_FLAG, id_bathMat);
                            default:
                                end_script();
                                break;
                        }
                    break;
                }
                break;            
            case r03_switch:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R03_SAY_HAY_ALGO_PLACENTERO_EN));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                    case USE:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_move_player_to_target();
                                break;
                            case 1:
                                script_play_sound(sd_switch);
                            break;
                            case 2:
                                script_player_take_state();
                                break;
                            case 3:
                                toggle_game_flag(BATH_LIGHT_OFF_FLAG);
                                set_room_light_off(is_game_flag(BATH_LIGHT_OFF_FLAG));
                                end_script();
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                }
                break;            
            case r03_door:
                switch(roomScript.verb)
                {
                    case GO:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                if (!is_game_flag(BATH_DOOR_OPEN_FLAG))
                                {
                                    script_say(txt(R03_SAY_LA_PUERTA_ESTA_CERRADA));
                                    end_script();
                                }
                                else
                                    script_move_player_to_target();
                                break;
                            case 1:
                                change_room_pos(CORRIDOR_ROOM_NUM, 154, 46);
                                end_script();
                            default:
                                end_script();
                                break;
                        }
                    break;
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R03_SAY_LA_PUERTA_DEL_BANO));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                    case OPEN:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                if (is_game_flag(BATH_DOOR_OPEN_FLAG))
                                {
                                    script_say(txt(R03_SAY_YA_ESTA_ABIERTA));
                                    end_script();
                                }
                                else                                
                                    script_move_player_to_target();
                                break;
                            case 1:
                                set_game_flag(BATH_DOOR_OPEN_FLAG);
                                play_sound(sd_doorOpen);
                                end_script();
                            default:
                                end_script();
                                break;
                        }
                    break;
                    case CLOSE:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                if (!is_game_flag(BATH_DOOR_OPEN_FLAG))
                                {
                                    script_say(txt(R03_SAY_YA_ESTA_CERRADA));
                                    end_script();
                                }
                                else                                
                                    script_move_player_to_target();

                                break;
                            case 1:
                                clear_game_flag(BATH_DOOR_OPEN_FLAG);
                                play_sound(sd_doorClose);
                                end_script();
                            default:
                                end_script();
                                break;
                        }
                    break;
                }
                break;            

        }
    }
}
