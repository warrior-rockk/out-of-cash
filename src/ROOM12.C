/*
=========================================================
 Room Number:   12
 Room Name:     12_schoolBath
=========================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "engine.h"
#include "room12.h"
#include "lang.h"

//Funtion to return the name of hotspot by color code
void r12_get_hotspot_name(uint8_t colorCode, char *s)
{
    //check the object
    switch(colorCode)
    {
        case r12_door:
                strcpy(s, txt(R12_STR_PUERTA));
            break;
        case r12_mirror:
                strcpy(s, txt(R12_STR_ESPEJO));
            break;
        case r12_towelDispenser:
                strcpy(s, txt(R12_STR_DISPENSADOR_PAPEL));
            break;
        case r12_washbowl:
                strcpy(s, txt(R12_STR_LAVABO));
            break;
        case r12_closedDoor:
                strcpy(s, txt(R12_STR_PUERTA));
            break;
        case r12_hole:
                strcpy(s, txt(R12_STR_AGUJERO));
            break;
        case r12_holeDoor:
                strcpy(s, txt(R12_STR_PUERTA));
            break;
        default:
            strcpy(s, "");
    }
}

//function to return default hotspot verb
enum verbs r12_get_default_hotspot_verb(uint8_t colorCode)
{
    //check the object
    switch(colorCode)
    {
        case r12_door:
            return GO;
            break;
        case r12_mirror:
            return LOOK;
            break;
        case r12_towelDispenser:
            return LOOK;
            break;
        case r12_washbowl:
            return LOOK;
            break;
        case r12_closedDoor:
            return OPEN;
            break;
        case r12_hole:
            return LOOK;
            break;
        case r12_holeDoor:
            return OPEN;
            break;
        default:
            return LOOK;
    }
}

//function to return room object info
tObject* r12_get_object_info(uint8_t numObject)
{
    if (numObject < R12_ROOM_NUM_OBJS)
        return &r12_object[numObject];
    else
        return NULL;
}

//function to init room
void r12_room_init()
{
    r12_dialogActor.talking = false;

    if (is_game_flag(BATHROOM_DOOR_OPEN_FLAG))
        start_script(R12_DOOR_CLOSE_SCRIPT);
        
    game_fade_in();
}

//global funcion to update room
void r12_room_update()
{
    //update room objects
    r12_update_room_objects();

    //update dialog line selection
    r12_update_dialog_selection();
    
    //update room script
    r12_update_room_script();
}

//update room objects
void r12_update_room_objects()
{
    r12_object[R12_DOOROPEN_OBJ_ID].active  = is_game_flag(SCHOOL_BATH_DOOR_OPEN_FLAG);
    r12_object[R12_FRONTDOOR_OBJ_ID].active = is_game_flag(SCHOOL_BATH_DOOR_OPEN_FLAG);
    r12_object[R12_DOOR_OBJ_ID].active      = is_game_flag(BATHROOM_DOOR_OPEN_FLAG);
}

//update dialog selection
void r12_update_dialog_selection()
{
    if (dialog.active && dialog.state == DIALOG_ST_SELECT)
    {
        switch (dialog.dialogId)
        {
            case 1:
                switch (dialog.node)
                {
                    case 0:
                        stop_dialog();
                    break;
                    case 1:
                        if (!is_game_flag(DIALOG_KNOW_ANSWERS))
                            dialog_add(txt(R12_DLG_A_QUE_TE_REFIERES),2);
                        else
                            dialog_add(txt(R12_DLG_DE_VERDAD_QUE_NECESITO), 3);
                        if (!is_game_flag(DIALOG_KNOW_ANSWERS) || is_game_flag(HISTORY_APPROVED_FLAG))
                            dialog_add(txt(R12_DLG_QUE_HACES_AHI_DENTRO),2);
                        else if (is_game_flag(ASKED_BY_HISTORY_ANSWERS))
                            dialog_add(txt(R12_DLG_YA_TIENES_LAS_RESPUESTAS), 1);
                        else
                            dialog_add(txt(R12_DLG_NECESITO_LAS_RESPUESTAS_DE), 2);
                        if (!is_game_flag(ASK_BY_WC_FLAG))
                            dialog_add(txt(R12_DLG_ESTA_ESTE_VATER_OCUPADO),1);
                        else
                            dialog_add(txt(R12_DLG_SIGUE_ESTE_VATER_OCUPADO),1);
                        dialog_add(txt(R12_DLG_HASTA_LUEGO),0);
                    break;
                    case 2:
                        dialog_add(txt(R12_DLG_PERO_ESTO_NO_ES),2);
                        dialog_add(txt(R12_DLG_COMO_SE_QUE_ERES),2);
                        dialog_add(txt(R12_DLG_GENIAL_NECESITO_LAS_RESPUEST), 3);
                        if (!is_game_flag(HISTORY_APPROVED_FLAG))
                            dialog_add(txt(R12_DLG_PERFECTO_NECESITO_LAS_RESPUE), 2);
                        dialog_add(txt(R12_DLG_GRACIAS_PERO_NO_GRACIAS), 1);
                    break;
                    case 3:
                        dialog_add(txt(R12_DLG_PERO_ES_QUE_NO),1);
                        if (is_game_flag(ASKED_BY_MATH_ANSWERS))
                        {
                            dialog_add(txt(R12_DLG_HAY_ALGO_QUE_PUEDAS), 1);
                            dialog_add(txt(R12_DLG_MUY_CARO_ME_ESPERARE), 0);
                        }
                        else
                            dialog_add(txt(R12_DLG_MUY_CARO_ME_ESPERARE), 0);
                    break;
                }
            break;
        }
    }
}

//update room script
void r12_update_room_script()
{
    //if script active is dialog type
    if (roomScript.active && roomScript.type == DIALOG_SCRIPT_TYPE)
    {
        //fixed step: say response line
        if (roomScript.step == 0)
        {
            begin_script();
            script_say(dialog.lineText[dialog.selLine - 1]);
        }
        else
        {
            //encode dialog id, node and selLine on integer value
            //1 digit for dialog id, 2 digit for dialog node and 1 digit for selLine
            switch (((dialog.dialogId - 1) * 1000) + ((dialog.node - 1) * 100) + dialog.selLine)
            {
                case 1:
                    if (!is_game_flag(DIALOG_KNOW_ANSWERS))
                    {
                       switch (roomScript.step)
                       {
                           case 1:
                               script_say_actor(txt(R12_ACT_DIME_CURSO_Y_ASIGNATURA), &r12_dialogActor);
                           break;
                           case 2:
                               script_say_actor(txt(R12_ACT_100_GARANTIZADO_O_DEVOLVEMOS), &r12_dialogActor);
                           break;
                           default:
                               set_game_flag(DIALOG_KNOW_ANSWERS);
                               script_next_dialog_node();
                               end_script();
                           break;
                       }
                    }
                    else
                        dialog_jump(2, 3, 3);
                break;
                case 2:
                    if (!is_game_flag(DIALOG_KNOW_ANSWERS) || is_game_flag(HISTORY_APPROVED_FLAG))
                    {
                        switch (roomScript.step)
                        {
                            case 1:
                                script_say_actor(txt(R12_ACT_COLEGA_ME_DEDICO_A), &r12_dialogActor);
                            break;
                            case 2:
                                script_say_actor(txt(R12_ACT_CONSIGO_LAS_RESPUESTAS_PARA), &r12_dialogActor);
                                break;
                            case 3:
                                script_say_actor(txt(R12_ACT_A_CAMBIO_DE_UNA), &r12_dialogActor);
                            break;
                            case 4:
                                script_say_actor(txt(R12_ACT_DE_ALGO_HAY_QUE), &r12_dialogActor);
                            break;
                            default:
                                set_game_flag(DIALOG_KNOW_ANSWERS);
                                script_next_dialog_node();
                                end_script();
                            break;
                        }
                    }
                    else
                        dialog_jump(2, 4, 1);
                break;
                case 3:
                    switch (roomScript.step)
                    {
                        case 1:
                            script_say_actor(txt(R12_ACT_ESTE_VATER_ESTA_RESERVADO), &r12_dialogActor);
                        break;
                        case 2:
                            script_say_actor(txt(R12_ACT_BUSCATE_OTRO_PARA_TUS), &r12_dialogActor);
                        break;
                        default:
                            set_game_flag(ASK_BY_WC_FLAG);
                            script_next_dialog_node();
                            end_script();
                        break;
                    }
                break;
                case 101:
                    switch (roomScript.step)
                    {
                        case 1:
                            script_say_actor(txt(R12_ACT_TIO_LA_LEGALIDAD_ES), &r12_dialogActor);
                        break;
                        case 2:
                            script_say_actor(txt(R12_ACT_ADEMAS_ESTAS_RESPUESTAS_NO), &r12_dialogActor);
                        break;
                        default:
                            script_next_dialog_node();
                            end_script();
                        break;
                    }
                break;
                case 102:
                    switch (roomScript.step)
                    {
                        case 1:
                            script_say_actor(txt(R12_ACT_TIO_SI_ESTAS_EN), &r12_dialogActor);
                        break;
                        case 2:
                            script_say_actor(txt(R12_ACT_AHORA_MISMO_SOY_TU), &r12_dialogActor);
                        break;
                        default:
                            script_next_dialog_node();
                            end_script();
                        break;
                    }
                break;
                case 103:
                    switch (roomScript.step)
                    {
                        case 1:
                            script_say_actor(txt(R12_ACT_DABUTEN_SON_1000_PESETAS), &r12_dialogActor);
                        break;
                        default:
                            script_next_dialog_node();
                            end_script();
                        break;
                    }
                break;
                case 104:
                    switch (roomScript.step)
                    {
                        case 1:
                            script_say_actor(txt(R12_ACT_LO_SIENTO_COLEGA_SE), &r12_dialogActor);
                        break;
                        case 2:
                            script_say_actor(txt(R12_ACT_PARECE_QUE_ES_UNA), &r12_dialogActor);
                        break;
                        default:
                            set_game_flag(ASKED_BY_HISTORY_ANSWERS);
                            script_next_dialog_node();
                            end_script();
                        break;
                    }
                break;
                case 201:
                    switch (roomScript.step)
                    {
                        case 1:
                            script_say_actor(txt(R12_ACT_MALA_SUERTE_CHAVAL), &r12_dialogActor);
                        break;
                        case 2:
                            script_say_actor(txt(R12_ACT_SI_NO_HAY_DINERO), &r12_dialogActor);
                        break;
                        default:
                            set_game_flag(ASKED_BY_MATH_ANSWERS);
                            script_next_dialog_node();
                            end_script();
                        break;
                    }
                break;
                case 202:
                    if (is_game_flag(ASKED_BY_MATH_ANSWERS))
                    {
                        switch (roomScript.step)
                        {
                            case 1:
                                script_say_actor(txt(R12_ACT_MMMM), &r12_dialogActor);
                            break;
                            case 2:
                                script_say_actor(txt(R12_ACT_NO_SE_MI_PRINCIPAL), &r12_dialogActor);
                            break;
                            case 3:
                                script_say_actor(txt(R12_ACT_PERO_NO_TE_CREAS), &r12_dialogActor);
                            break;
                            case 4:
                                script_say_actor(txt(R12_ACT_TAMBIEN_TENGO_GUSTOS_MUY), &r12_dialogActor);
                            break;
                            case 5:
                                script_say_actor(txt(R12_ACT_ME_GUSTA_EL_BUEN), &r12_dialogActor);
                            break;
                            case 6:
                                script_say_actor(txt(R12_ACT_LOS_COMICS), &r12_dialogActor);
                            break;
                            case 7:
                                script_say_actor(txt(R12_ACT_Y_SOBRETODO_EL_MANGA), &r12_dialogActor);
                            break;
                            case 8:
                                script_say_actor(txt(R12_ACT_SI_PUDIERAS_CONSEGUIRME_ALGO), &r12_dialogActor);
                            break;
                            default:
                                set_game_flag(INFO_ANIME_FLAG);
                                script_next_dialog_node();
                                end_script();
                            break;
                        }
                    }
                    else
                    {
                        script_next_dialog_node();
                        end_script();
                    }
                break;
                default:
                    script_next_dialog_node();
                    end_script();
                break;
            }
        }
    }

    //if script active is room script type
    if (roomScript.active && roomScript.type == ROOM_SCRIPT_TYPE)
    {
        //sequence actions
        switch (roomScript.object)
        {
            case r12_door:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R12_SAY_ES_LA_PUERTA_QUE));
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
                                set_game_flag(BATHROOM_DOOR_OPEN_FLAG);
                                roomScript.hsY = get_player_pos_y();
                                script_player_take_state();
                            break;
                            default:
                                change_room_pos(SCHOOL_ROOM_NUM, 607, 84);
                                end_script();
                            break;
                        }
                    break;
                }
                break;            
            case r12_mirror:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                if (!is_game_flag(SCHOOLBATH_MIRROR_MSG_FLAG))
                                {
                                    set_game_flag(SCHOOLBATH_MIRROR_MSG_FLAG);
                                    inc_game_var(MIRROR_MSG_COUNT_VAR);
                                }
                                switch (get_game_var(MIRROR_MSG_COUNT_VAR))
                                {
                                    case 1:
                                        script_say(txt(R12_SAY_EL_PROGRAMADOR_DEL_JUEGO));
                                        break;
                                    case 2:
                                        script_say(txt(R12_SAY_OTRO_ESPEJO_CON_REFLEJO));
                                        break;
                                    case 3:
                                        script_say(txt(R12_SAY_CON_LO_POCO_QUE));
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
            case r12_towelDispenser:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R12_SAY_UN_DISPENSADOR_DE_PAPEL));
                                break;
                            default:
                                script_say(txt(R12_SAY_TAN_INUTIL_COMO_SU));
                                end_script();
                                break;
                        }
                    break;
                    case USE:
                    case TAKE:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R12_SAY_PREFIERO_QUE_NO));
                                break;
                            default:
                                script_say(txt(R12_SAY_ESTE_PAPEL_CORTA_MAS));
                                end_script();
                                break;
                        }
                    break;
                }
                break;            
            case r12_washbowl:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R12_SAY_SE_LAVARA_ALGUIEN_LAS));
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
                                script_move_player(138, roomScript.hsY);
                            break;
                            case 1:
                                change_player_dir(DIR_BACK);
                                play_player_animation(ANIM_PLY_WASH_HANDS);
                                script_play_sound_wait(sd_washHands);
                            break;
                            default:
                                stop_player_animation();
                                change_player_dir(DIR_RIGHT);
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
                                        script_say(txt(R12_SAY_NO_DEBERIA_MOJAR_LOS));
                                        break;
                                    default:
                                        script_say(txt(R12_SAY_DEBERIA_USAR_ALGO_MAS));
                                        end_script();
                                        break;
                                }
                            break;
                        }
                    break;
                }
                break;            
            case r12_closedDoor:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R12_SAY_UN_WC_CON_TODAS));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                    case OPEN:
                    case USE:
                    case GO:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_move_player_to_target();
                            break;
                            case 1:
                                script_play_sound(sd_doorOpen);
                            break;
                            case 2:
                                set_game_flag(SCHOOL_BATH_DOOR_OPEN_FLAG);
                                script_player_take_state();
                            break;
                            case 3:
                                script_move_player_no_clip(258, 92);
                            break;
                            case 4:
                                script_play_sound_wait(sd_urinating);
                            break;
                            case 5:
                                script_play_sound(sd_toiletFlush);
                            break;
                            case 6:
                                script_wait(40);
                            break;
                            case 7:
                                script_move_player_no_clip(170, 92);
                            break;
                            case 8:
                                script_say(txt(R12_SAY_BUF_IBA_A_ESPERARME));
                            break;
                            case 9:
                                script_play_sound(sd_doorClose);
                            break;
                            case 10:
                                change_player_dir(DIR_RIGHT);
                                script_player_take_state();
                            break;
                            default:
                                clear_game_flag(SCHOOL_BATH_DOOR_OPEN_FLAG);
                                end_script();
                                break;
                        }
                    break;
                }
                break;            
            case r12_hole:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R12_SAY_PARECE_QUE_HAY_ALGUIEN));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                    case TALK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                if (is_game_flag(MATH_APPROVED_FLAG))
                                {
                                    script_say(txt(R12_SAY_YA_NO_NECESITO_NADA));
                                    end_script();
                                }
                                else
                                    script_move_player(148, 133);
                                break;
                            case 1:
                                change_player_dir(DIR_RIGHT);
                                script_say(txt(R12_SAY_HOLA));
                            break;
                            case 2:
                                script_say_actor(txt(R12_ACT_CURSO_Y_ASIGNATURA), &r12_dialogActor);
                                break;
                            default:
                                script_start_dialog(1);
                                end_script();
                                break;
                        }
                    break;
                    case USE_WITH:
                    case GIVE:
                        switch (roomScript.invObject)
                        {
                            case id_photocopy:
                                if (!is_game_flag(INFO_ANIME_FLAG))
                                {
                                    script_say(txt(R12_SAY_PORQUE_DEBERIA_DARLE_ESTA));
                                    end_script();
                                }
                                else
                                {
                                    switch (roomScript.step)
                                    {
                                        case 0:
                                            begin_script();
                                            script_say(txt(R12_SAY_PERDONA));
                                        break;
                                        case 1:
                                            script_say_actor(txt(R12_ACT_QUE_QUIERES_TIO), &r12_dialogActor);
                                        break;
                                        case 2:
                                            script_say(txt(R12_SAY_DECIAS_QUE_TE_GUSTABA));
                                        break;
                                        case 3:
                                            script_say(txt(R12_SAY_PUES_TENGO_ESTA_FOTOCOPIA));
                                        break;
                                        case 4:
                                            script_say_actor(txt(R12_ACT_UNA_FOTOCOPIA_DE_DRAGON), &r12_dialogActor);
                                        break;
                                        case 5:
                                            script_say_actor(txt(R12_ACT_COLEGA_ERES_UN_CRACK), &r12_dialogActor);
                                        break;
                                        case 6:
                                            script_say_actor(txt(R12_ACT_DAMELA_Y_TE_DARE), &r12_dialogActor);
                                            r12_object[R12_HAND_OBJ_ID].active = true;
                                        break;
                                        case 7:
                                            script_move_player(207, 114);
                                        break;
                                        case 8:
                                            script_player_take_state();
                                        break;
                                        case 9:
                                            r12_object[R12_HAND_OBJ_ID].active = false;
                                            script_remove_inv_object(id_photocopy);
                                        break;
                                        case 10:
                                            script_say_actor(txt(R12_ACT_WOW_GRACIAS_ENCIMA_ES), &r12_dialogActor);
                                        break;
                                        case 11:
                                            script_say_actor(txt(R12_ACT_AQUI_TIENES_LAS_RESPUESTAS), &r12_dialogActor);
                                            r12_object[R12_HANDEXAM_OBJ_ID].active = true;
                                        break;
                                        case 12:
                                            script_take_object(&r12_object[R12_HANDEXAM_OBJ_ID].active, MATH_APPROVED_FLAG, id_answers);
                                            r12_object[R12_HAND_OBJ_ID].active = true;
                                        break;
                                        case 13:
                                            script_say(txt(R12_SAY_GRACIAS));
                                        break;
                                        case 14:
                                            if (is_game_flag(MATH_APPROVED_FLAG) && is_game_flag(HISTORY_APPROVED_FLAG) && is_game_flag(PE_APPROVED_FLAG))
                                                play_sound(sd_completed);
                                            else
                                                play_sound(sd_approved);
                                            roomScript.step++;
                                        break;
                                        case 15:
                                            r12_object[R12_HAND_OBJ_ID].active = false;
                                            if (is_game_flag(MATH_APPROVED_FLAG) && is_game_flag(HISTORY_APPROVED_FLAG) && is_game_flag(PE_APPROVED_FLAG))
                                            {
                                                script_say(txt(R12_SAY_GENIAL_YA_HE_APROBADO));
                                            }
                                            else
                                            {
                                                script_say(txt(R12_SAY_CON_ESTAS_RESPUESTAS_YA));
                                            }
                                        break;
                                        default:
                                            end_script();
                                            break;
                                    }
                                }
                            break;
                            case id_coin:
                                begin_script();
                                script_say(txt(R12_SAY_DEBERIA_GUARDARME_TODO_EL));
                                end_script();
                            break;
                            default:
                                begin_script();
                                switch (rand() % 4)
                                {
                                    case 0:
                                        script_say_actor(txt(R12_ACT_TIO_PARA_QUE_QUIERO), &r12_dialogActor);
                                    break;
                                    case 1:
                                        script_say_actor(txt(R12_ACT_PASO_COLEGA), &r12_dialogActor);
                                    break;
                                    case 2:
                                        script_say_actor(txt(R12_ACT_NASTI_DE_PLASTI), &r12_dialogActor);
                                    break;
                                    case 3:
                                        script_say_actor(txt(R12_ACT_NO_GRACIAS), &r12_dialogActor);
                                    break;
                                    case 4:
                                        script_say_actor(txt(R12_ACT_PARA_TI_TIO), &r12_dialogActor);
                                    break;
                                }
                                end_script();
                            break;
                        }
                    break;
                }
                break;            
            case r12_holeDoor:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R12_SAY_LA_PUERTA_DE_ESTE));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                    case OPEN:
                    case USE:
                    case GO:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_move_player_to_target();
                            break;
                            case 1:
                                script_player_take_state();
                            break;
                            case 2:
                                script_say_actor(txt(R12_ACT_OCUPADO), &r12_dialogActor);
                                play_player_animation(ANIM_PLY_SURPRISE);
                            break;
                            case 3:
                                stop_player_animation();
                                script_say(txt(R12_SAY_PERDON));
                            break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                }
            break;
            case R12_DOOR_CLOSE_SCRIPT:
                switch(roomScript.step)
                {
                    case 0:
                        change_player_dir(DIR_RIGHT);
                        script_wait(1);
                    break;
                    case 1:
                        roomScript.hsY = get_player_pos_y();
                        script_player_take_state();
                    break;
                    case 2:
                        play_sound_rnd(sd_doorClose);
                        clear_game_flag(BATHROOM_DOOR_OPEN_FLAG);
                        roomScript.step++;
                    break;
                    default:
                        end_script();
                    break;
                }
            break;

        }
    }
}