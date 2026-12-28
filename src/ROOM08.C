/*
=========================================================
 Room Number:   08
 Room Name:     08_computerRoom
=========================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "engine.h"
#include "room08.h"
#include "lang.h"

//Funtion to return the name of hotspot by color code
void r08_get_hotspot_name(uint8_t colorCode, char *s)
{
    //check the object
    switch(colorCode)
    {
        case r08_door:
                strcpy(s, txt(R08_STR_PUERTA));
            break;
        case r08_window:
                strcpy(s, txt(R08_STR_VENTANA));
            break;
        case r08_computer3:
                strcpy(s, txt(R08_STR_ORDENADOR));
            break;
        case r08_manual:
                strcpy(s, txt(R08_STR_MANUAL));
            break;
        case r08_computer1:
                strcpy(s, txt(R08_STR_ORDENADOR));
            break;
        case r08_nerd:
                strcpy(s, txt(R08_STR_FRIKI));
            break;
        case r08_computer2:
                strcpy(s, txt(R08_STR_ORDENADOR));
            break;
        case r08_chair:
                strcpy(s, txt(R08_STR_SILLA));
            break;
        default:
            strcpy(s, "");
    }
}

//function to return default hotspot verb
enum verbs r08_get_default_hotspot_verb(uint8_t colorCode)
{
    //check the object
    switch(colorCode)
    {
        case r08_door:
            return GO;
            break;
        case r08_window:
            return LOOK;
            break;
        case r08_computer3:
            return LOOK;
            break;
        case r08_manual:
            return LOOK;
            break;
        case r08_computer1:
            return LOOK;
            break;
        case r08_nerd:
            return TALK;
            break;
        case r08_computer2:
            return LOOK;
            break;
        case r08_chair:
            return LOOK;
            break;
        default:
            return LOOK;
    }
}

//function to return room object info
tObject* r08_get_object_info(uint8_t numObject)
{
    if (numObject < R08_ROOM_NUM_OBJS)
        return &r08_object[numObject];
    else
        return NULL;
}

//function to init room
void r08_room_init()
{
    r08_dialogActor.talking = false;
    clear_game_flag(START_CREDITS_FLAG);
    
    game_fade_in();

    if (is_game_flag(PLAYER_ROCKING_FLAG))
        start_script(R08_EPILOGUE_SCRIPT);
    else if (is_game_flag(COMPUTER_DOOR_OPEN_FLAG))
        start_script(R08_DOOR_CLOSE_SCRIPT);
        
}

//global funcion to update room
void r08_room_update()
{
    //update room objects
    r08_update_room_objects();

    //update dialog line selection
    r08_update_dialog_selection();
    
    //update room script
    r08_update_room_script();
}

//update room objects
void r08_update_room_objects()
{
    //nerd object
    if (is_game_flag(NERD_ERROR_2_FLAG))
    {
        r08_object[R08_NERD_OBJ_ID].x = 115;
        r08_object[R08_NERD_OBJ_ID].y = 100;

        if (r08_dialogActor.talking)
        {
            object_play_animation(&r08_object[R08_NERD_OBJ_ID], r08d_objIdle, r08_animations, R08_ANIM_ERROR_TALK);
        }
        else
        {
            object_play_animation(&r08_object[R08_NERD_OBJ_ID], r08d_objIdle, r08_animations, R08_ANIM_ERROR_IDLE);
        }
    }
    else if (is_game_flag(NERD_ERROR_FLAG))
    {
        r08_object[R08_NERD_OBJ_ID].x = 115;
        r08_object[R08_NERD_OBJ_ID].y = 100;

        object_play_animation(&r08_object[R08_NERD_OBJ_ID], r08d_objIdle, r08_animations, R08_ANIM_ERROR);
    }
    else if (is_game_flag(NERD_COSTUME_FLAG))
    {
        r08_object[R08_NERD_OBJ_ID].x = 135;
        r08_object[R08_NERD_OBJ_ID].y = 106;

        if (r08_dialogActor.talking)
        {
            object_play_animation(&r08_object[R08_NERD_OBJ_ID], r08d_objIdle, r08_animations, R08_ANIM_COSTUME_TALK);
        }
        else
        {
            object_play_animation(&r08_object[R08_NERD_OBJ_ID], r08d_objIdle, r08_animations, R08_ANIM_COSTUME_IDLE);
        }
    }
    else if (is_game_flag(NERD_COSTUME_PLAYING_FLAG))
    {
        r08_object[R08_NERD_OBJ_ID].x = 115;
        r08_object[R08_NERD_OBJ_ID].y = 100;
        
        if (r08_dialogActor.talking)
            object_play_animation(&r08_object[R08_NERD_OBJ_ID], r08d_objPlay1, r08_animations, R08_ANIM_COSTUME_PLAY_TALK);
        else
            object_play_animation(&r08_object[R08_NERD_OBJ_ID], r08d_objPlay1, r08_animations, R08_ANIM_COSTUME_PLAYING);
    }
    else if (is_game_flag(NERD_SIDE_FLAG))
    {
        r08_object[R08_NERD_OBJ_ID].x = 115;
        r08_object[R08_NERD_OBJ_ID].y = 100;
        
        if (r08_dialogActor.talking)
        {
            object_play_animation(&r08_object[R08_NERD_OBJ_ID], r08d_objIdle, r08_animations, R08_ANIM_TALK);
        }
        else
        {
            object_play_animation(&r08_object[R08_NERD_OBJ_ID], r08d_objIdle, r08_animations, R08_ANIM_IDLE);
        }
    }
    else
    {
        r08_object[R08_NERD_OBJ_ID].x = 115;
        r08_object[R08_NERD_OBJ_ID].y = 100;

        if (r08_dialogActor.talking)
        {
            object_play_animation(&r08_object[R08_NERD_OBJ_ID], r08d_objPlay1, r08_animations, R08_ANIM_TALK_PLAYING);
        }
        else
        {
            object_play_animation(&r08_object[R08_NERD_OBJ_ID], r08d_objPlay1, r08_animations, R08_ANIM_PLAYING);
        }
    }

    r08_object[R08_DOOR_OBJ_ID].active =  is_game_flag(COMPUTER_DOOR_OPEN_FLAG);
}

//update dialog selection
void r08_update_dialog_selection()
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
                        if (!is_game_flag(NERD_HELP_FLAG))
                            dialog_add(txt(R08_DLG_A_QUE_ESTAS_JUGANDO),2);
                        else
                            dialog_add(txt(R08_DLG_ENTONCES_ME_AYUDARAS_A),6);
                        dialog_add(txt(R08_DLG_ESTAS_USANDO_EL_AULA),1);
                        dialog_add(txt(R08_DLG_NO_TE_MOLESTO), 0);
                    break;
                    case 2:
                        dialog_add(txt(R08_DLG_EL_JUEGO_DE_ESTRATEGIA),2);
                        dialog_add(txt(R08_DLG_PARECE_QUE_SE_TE),3);
                        dialog_add(txt(R08_DLG_PREFIERO_LAS_AVENTURAS_GRAFI), 2);
                        dialog_add(txt(R08_DLG_NO_TE_QUIERO_DISTRAER), 1);
                    break;
                    case 3:
                        dialog_add(txt(R08_DLG_NO_TIENES_UN_POCO), 3);
                        dialog_add(txt(R08_DLG_SI_SE_TE_DA),4);
                        dialog_add(txt(R08_DLG_MUY_INTERESANTE), 2);
                    break;
                    case 4:
                        dialog_add(txt(R08_DLG_SI_ME_AYUDAS_PUEDES),0);
                        dialog_add(txt(R08_DLG_SI_ME_AYUDAS_IRE),0);
                        dialog_add(txt(R08_DLG_SI_ME_AYUDAS_TE),0);
                        dialog_add(txt(R08_DLG_BUENO_DEJALO), 0);
                    break;
                    case 6:
                        dialog_add(txt(R08_DLG_QUE_NECESITO_PARA_EL),0);
                        dialog_add(txt(R08_DLG_GENIAL_GRACIAS),0);
                    break;
                }
            break;
        }
    }
}

//update room script
void r08_update_room_script()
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
                    switch (roomScript.step)
                    {
                        case 1:
                            if (!is_game_flag(NERD_HELP_FLAG))
                                script_say_actor(txt(R08_ACT_ESTOY_JUGANDO_AL_AGE), &r08_dialogActor);
                            else
                                dialog_jump(5, 1, 6);
                        break;
                        case 2:
                            script_say_actor(txt(R08_ACT_EL_JUEGO_DE_ESTRATEGIA), &r08_dialogActor);
                        break;
                        case 3:
                            script_say_actor(txt(R08_ACT_ESTOY_USANDO_TODOS_MIS), &r08_dialogActor);
                        break;
                        case 4:
                            script_say_actor(txt(R08_ACT_ME_ENCANTA_JUGAR_A), &r08_dialogActor);
                        break;
                        case 5:
                            set_game_flag(NERD_SIDE_FLAG);                            
                            script_say_actor(txt(R08_ACT_MI_TERAPEUTA_DICE_QUE), &r08_dialogActor);
                        break;
                        case 6:
                            script_wait(3);
                        break;
                        case 7:
                            script_say_actor(txt(R08_ACT_SI_QUIERES_PUEDES_JUGAR), &r08_dialogActor);
                        break;
                        case 8:
                            script_say_actor(txt(R08_ACT_O_VENIR_A_MI), &r08_dialogActor);
                        break;
                        case 9:
                            script_say_actor(txt(R08_ACT_O_PODEMOS_MERENDAR_Y), &r08_dialogActor);
                        break;
                        case 10:
                            script_say_actor(txt(R08_ACT_TENGO_UNA_CAMPANA_PENSADA), &r08_dialogActor);
                        break;
                        case 11:
                            script_say(txt(R08_SAY_BASTA));
                        break;
                        case 12:
                            script_say(txt(R08_SAY_NO_ME_INTERESA_GRACIAS));
                        break;
                        case 13:
                            script_say_actor(txt(R08_ACT_COMO_QUIERAS), &r08_dialogActor);
                        break;
                        default:
                            clear_game_flag(NERD_SIDE_FLAG);
                            script_next_dialog_node();
                            end_script();
                        break;
                    }
                break;
                case 2:
                    switch (roomScript.step)
                    {
                        case 1:
                            script_say_actor(txt(R08_ACT_Y_TU_LE_DIJISTE), &r08_dialogActor);
                        break;
                        case 2:
                            script_wait(2);
                        break;
                        case 3:
                            script_say(txt(R08_SAY_TOUCHE));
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
                            set_game_flag(NERD_SIDE_FLAG);
                            script_say_actor(txt(R08_ACT_ME_ENCANTAN_LOS_JUEGOS), &r08_dialogActor);
                        break;
                        case 2:
                            script_say_actor(txt(R08_ACT_TODO_LO_QUE_TENGA), &r08_dialogActor);
                        break;
                        case 3:
                            script_say_actor(txt(R08_ACT_Y_DESTRUIR_EJERCITOS_ENEMIGO), &r08_dialogActor);
                        break;
                        case 4:
                            script_say_actor(txt(R08_ACT_Y_NO_TE_CREAS), &r08_dialogActor);
                        break;
                        default:
                            clear_game_flag(NERD_SIDE_FLAG);
                            script_next_dialog_node();
                            end_script();
                        break;
                    }
                break;
                case 101:
                    switch (roomScript.step)
                    {
                        case 1:
                            script_say_actor(txt(R08_ACT_TAMBIEN_ME_ENCANTA), &r08_dialogActor);
                        break;
                        case 2:
                            script_say_actor(txt(R08_ACT_TODO_LO_QUE_TENGA), &r08_dialogActor);
                        break;
                        case 3:
                            set_game_flag(NERD_SIDE_FLAG);
                            script_say_actor(txt(R08_ACT_Y_NO_SOLO_JUEGO), &r08_dialogActor);
                        break;
                        default:
                            clear_game_flag(NERD_SIDE_FLAG);
                            script_next_dialog_node();
                            end_script();
                        break;
                    }
                break;
                case 103:
                    switch (roomScript.step)
                    {
                        case 1:
                            script_say_actor(txt(R08_ACT_QUIEN_JUEGA_A_ESO), &r08_dialogActor);
                        break;
                        case 2:
                            script_wait(5);
                        break;
                        case 3:
                            play_player_animation(ANIM_PLY_LOOK_FRONT);
                            script_wait(10);
                        break;
                        case 4:
                            play_player_animation(ANIM_PLY_SMILE_FRONT);
                            script_wait(10);
                        break;
                        default:
                            stop_player_animation();
                            script_next_dialog_node();
                            end_script();
                        break;
                    }
                break;
                case 201:
                    switch (roomScript.step)
                    {
                        case 1:
                            script_say_actor(txt(R08_ACT_NO_LO_CREAS), &r08_dialogActor);
                        break;
                        case 2:
                            script_say_actor(txt(R08_ACT_CREO_QUE_ES_UNA), &r08_dialogActor);
                        break;
                        case 3:
                            script_say_actor(txt(R08_ACT_Y_TAMPOCO_ES_QUE), &r08_dialogActor);
                        break;
                        case 4:
                            set_game_flag(NERD_SIDE_FLAG);
                            script_wait(20);
                        break;
                        case 5:
                            clear_game_flag(NERD_SIDE_FLAG);
                            script_say_actor(txt(R08_ACT_NO_NO_NO_ESTARIA), &r08_dialogActor);
                        break;
                        default:
                            script_next_dialog_node();
                            end_script();
                        break;
                    }
                break;
                case 202:
                    switch (roomScript.step)
                    {
                        case 1:
                            script_say(txt(R08_SAY_NECESITO_APROBAR_EL_EXAMEN));
                        break;
                        case 2:
                            script_say_actor(txt(R08_ACT_CLARO_AMIGO_PODEMOS_QUEDAR), &r08_dialogActor);
                        break;
                        case 3:
                            script_say(txt(R08_SAY_MMM_ESTABA_PENSANDO_MEJOR));
                        break;
                        case 4:
                            set_game_flag(NERD_SIDE_FLAG);
                            script_say_actor(txt(R08_ACT_A_QUE_TE_REFIERES), &r08_dialogActor);
                        break;
                        case 5:
                            script_say(txt(R08_SAY_ESTABA_PENSANDO_EN_QUE));
                        break;
                        case 6:
                            script_wait(20);
                        break;
                        case 7:
                            script_say_actor(txt(R08_ACT_PERO), &r08_dialogActor);
                        break;
                        case 8:
                            script_wait(10);
                        break;
                        case 9:
                            script_say_actor(txt(R08_ACT_NO_SERIA_METERME_EN), &r08_dialogActor);
                        break;
                        case 10:
                            script_say(txt(R08_SAY_QUE_VA_LO_TENGO));
                        break;
                        case 11:
                            script_say(txt(R08_SAY_NADIE_LO_NOTARA));
                        break;
                        case 12:
                            script_say_actor(txt(R08_ACT_NO_SE_NO_LO), &r08_dialogActor);
                        break;
                        default:
                            clear_game_flag(NERD_SIDE_FLAG);
                            script_next_dialog_node();
                            end_script();
                        break;
                    }
                break;
                case 301:
                case 302:
                case 303:
                    switch (roomScript.step)
                    {
                        case 1:
                            set_game_flag(NERD_SIDE_FLAG);
                            script_say_actor(txt(R08_ACT_OH_EN_SERIO), &r08_dialogActor);
                        break;
                        case 2:
                            script_say_actor(txt(R08_ACT_DE_ACUERDO_TE_AYUDARE), &r08_dialogActor);
                        break;
                        case 3:
                            script_say_actor(txt(R08_ACT_CONSIGUEME_ALGO_PARA_DISFRAZ), &r08_dialogActor);
                        break;
                        default:
                            clear_game_flag(NERD_SIDE_FLAG);
                            set_game_flag(NERD_HELP_FLAG);
                            script_next_dialog_node();
                            end_script();
                        break;
                    }
                break;
                case 401:
                    switch (roomScript.step)
                    {
                        case 1:
                            script_say_actor(txt(R08_ACT_SI_TE_AYUDARE), &r08_dialogActor);
                        break;
                        case 2:
                            script_say_actor(txt(R08_ACT_CONSIGUEME_ALGO_PARA_DISFRAZ), &r08_dialogActor);
                        break;
                        default:
                            script_next_dialog_node();
                            end_script();
                        break;
                    }
                break;
                case 501:
                    switch (roomScript.step)
                    {
                        case 1:
                            script_say_actor(txt(R08_ACT_PUES_NO_SE), &r08_dialogActor);
                        break;
                        case 2:
                            if (!is_game_flag(BRAIN_COSTUME_FLAG))
                                script_say_actor(txt(R08_ACT_CONSIGUE_ALGO_PARA_EL), &r08_dialogActor);
                            else
                                roomScript.step++;
                        break;
                        case 3:
                            if (!is_game_flag(SHIRT_COSTUME_FLAG))
                            {
                                if (is_game_flag(BRAIN_COSTUME_FLAG))
                                    script_say_actor(txt(R08_ACT_CONSIGUE_ALGUNA_CAMISETA_COM), &r08_dialogActor);
                                else
                                    script_say_actor(txt(R08_ACT_ALGUNA_CAMISETA_COMO_LAS), &r08_dialogActor);
                            }
                            else
                                roomScript.step++;
                        break;
                        case 4:
                            if (!is_game_flag(JEANS_COSTUME_FLAG))
                            {
                                if (is_game_flag(BRAIN_COSTUME_FLAG) || is_game_flag(SHIRT_COSTUME_FLAG))
                                    script_say_actor(txt(R08_ACT_CONSIGUE_ALGUN_PANTALON_PARE), &r08_dialogActor);
                                else
                                    script_say_actor(txt(R08_ACT_Y_ALGUN_PANTALON_PARECIDO), &r08_dialogActor);
                            }
                            else
                                roomScript.step++;
                        break;
                        case 5:
                            script_say_actor(txt(R08_ACT_Y_CON_ESO_LO), &r08_dialogActor);
                        break;
                        default:
                            script_next_dialog_node();
                            end_script();
                        break;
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
            case r08_door:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R08_SAY_ES_LA_PUERTA_QUE));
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
                                set_game_flag(COMPUTER_DOOR_OPEN_FLAG);
                                roomScript.hsY = get_player_pos_y();
                                script_player_take_state();
                            break;
                            default:
                                change_room_pos(SCHOOL_ROOM_NUM, 272, 84);
                                end_script();
                            break;
                        }
                    break;
                }
                break;            
            case r08_window:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R08_SAY_ESTA_VENTANA_AL_EXTERIOR));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;                    
                }
                break;            
            case r08_computer3:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R08_SAY_LOS_ORDENADORES_DEL_INSTITUT));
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
                                script_say(txt(R08_SAY_NO_TENGO_TIEMPO_PARA));
                            break;
                            case 1:
                                script_say(txt(R08_SAY_HE_DE_APROBAR_LAS));
                            break;
                            case 2:
                                script_say(txt(R08_SAY_ADEMAS_ESE_ORDENADOR_TIENE));
                            break;
                            default:
                                end_script();
                            break;
                        }
                    break;
                }
                break;            
            case r08_manual:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R08_SAY_UN_MANUAL_DE_Q));
                            break;
                            case 1:
                                script_say(txt(R08_SAY_APRENDA_A_PROGRAMAR_DESDE));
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
                                script_say(txt(R08_SAY_NO_ME_HACE_FALTA));
                            break;
                            case 1:
                                script_say(txt(R08_SAY_YO_YA_ME_PASE));
                            break;
                            default:
                                end_script();
                            break;
                        }
                    break;
                }
                break;            
            case r08_computer1:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R08_SAY_PARECE_QUE_ESTA_JUGANDO));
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
                                script_say(txt(R08_SAY_NO_PUEDO_USARLO));
                            break;
                            case 1:
                                script_say(txt(R08_SAY_EL_FRIKI_ESTA_JUGANDO));
                            break;
                            default:
                                end_script();
                            break;
                        }
                    break;
                }
                break;            
            case r08_nerd:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                if (is_game_flag(NERD_COSTUME_PLAYING_FLAG))
                                    script_say(txt(R08_SAY_SUPUESTAMENTE_ESTA_DISFRAZAD));
                                else
                                    script_say(txt(R08_SAY_ESTE_CHAVAL_ES_EL));
                                break;
                            case 1:
                                if (is_game_flag(NERD_COSTUME_PLAYING_FLAG))
                                {
                                    script_say(txt(R08_SAY_CREO_QUE_ESTO_VA));
                                    end_script();
                                }
                                else
                                script_say(txt(R08_SAY_SIEMPRE_ESTA_METIDO_EN));
                            break;
                            case 2:
                                script_say(txt(R08_SAY_NO_PARECE_QUE_TENGA));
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
                                if (!is_game_flag(HISTORY_APPROVED_FLAG))
                                    script_move_player(214, 126);
                                else
                                {
                                    script_say(txt(R08_SAY_YA_ME_HA_SIDO));
                                    end_script();
                                }
                                break;
                            case 1:
                                change_player_dir(DIR_LEFT);
                                script_start_dialog(1);
                            break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                    case USE_WITH:
                    case GIVE:
                        switch (roomScript.invObject)
                        {
                            case id_brain:
                                switch (roomScript.step)
                                {
                                    case 0:
                                        begin_script();
                                        if (!is_game_flag(NERD_HELP_FLAG))
                                        {
                                            script_say_actor(txt(R08_ACT_Y_QUE_HAGO_CON), &r08_dialogActor);
                                            end_script();
                                        }
                                        else
                                            script_say_actor(txt(R08_ACT_PODRIA_SERVIR_COMO_PELO), &r08_dialogActor);
                                    break;
                                    default:
                                        end_script();
                                    break;
                                }
                            break;
                            case id_blackBrain:
                                switch (roomScript.step)
                                {
                                    case 0:
                                        begin_script();
                                        if (!is_game_flag(NERD_HELP_FLAG))
                                        {
                                            script_say_actor(txt(R08_ACT_PARA_QUE_ME_DAS), &r08_dialogActor);
                                            end_script();
                                        }
                                        else
                                            script_move_player(186, 130);
                                    break;
                                    case 1:
                                        change_player_dir(DIR_LEFT);
                                        script_player_take_state();
                                        object_play_animation(&r08_object[R08_NERD_OBJ_ID], r08d_objIdle, r08_animations, R08_ANIM_TAKE);
                                    break;
                                    case 2:
                                        script_remove_inv_object(id_blackBrain);
                                        set_game_flag(BRAIN_COSTUME_FLAG);
                                    break;
                                    case 3:
                                        script_say_actor(txt(R08_ACT_PERFECTO_USAREMOS_ESTO_PARA), &r08_dialogActor);
                                    break;
                                    case 4:
                                        start_script(R08_COSTUME_COMPLETE_SCRIPT);
                                    break;
                                    default:
                                        end_script();
                                    break;
                                }
                            break;
                            case id_starShirt:
                                switch (roomScript.step)
                                {
                                    case 0:
                                        begin_script();
                                        if (!is_game_flag(NERD_HELP_FLAG))
                                        {
                                            script_say_actor(txt(R08_ACT_PARA_QUE_ME_DAS), &r08_dialogActor);
                                            end_script();
                                        }
                                        else
                                            script_move_player(186, 130);
                                    break;
                                    case 1:
                                        change_player_dir(DIR_LEFT);
                                        script_player_take_state();
                                        object_play_animation(&r08_object[R08_NERD_OBJ_ID], r08d_objIdle, r08_animations, R08_ANIM_TAKE);
                                    break;
                                    case 2:
                                        script_remove_inv_object(id_starShirt);
                                        set_game_flag(SHIRT_COSTUME_FLAG);
                                    break;
                                    case 3:
                                        script_say_actor(txt(R08_ACT_MUY_BIEN_ESTO_SERVIRA), &r08_dialogActor);
                                    break;
                                    case 4:
                                        start_script(R08_COSTUME_COMPLETE_SCRIPT);
                                    break;
                                    default:
                                        end_script();
                                    break;
                                }
                            break;
                            case id_jeans:
                                switch (roomScript.step)
                                {
                                    case 0:
                                        begin_script();
                                        if (!is_game_flag(NERD_HELP_FLAG))
                                        {
                                            script_say_actor(txt(R08_ACT_PARA_QUE_ME_DAS), &r08_dialogActor);
                                            end_script();
                                        }
                                        else
                                            script_move_player(186, 130);                                            
                                    break;
                                    case 1:
                                        change_player_dir(DIR_LEFT);
                                        script_player_take_state();
                                        object_play_animation(&r08_object[R08_NERD_OBJ_ID], r08d_objIdle, r08_animations, R08_ANIM_TAKE);
                                    break;
                                    case 2:
                                        script_remove_inv_object(id_jeans);
                                        set_game_flag(JEANS_COSTUME_FLAG);
                                    break;
                                    case 3:
                                        script_say_actor(txt(R08_ACT_OH_SI_ESTO_NOS), &r08_dialogActor);
                                    break;
                                    case 4:
                                        start_script(R08_COSTUME_COMPLETE_SCRIPT);
                                    break;
                                    default:
                                        end_script();
                                    break;
                                }
                            break;
                            case id_shirt:
                                switch (roomScript.step)
                                {
                                    case 0:
                                        begin_script();
                                        if (!is_game_flag(NERD_HELP_FLAG))
                                        {
                                            script_say_actor(txt(R08_ACT_OYE_NO_ME_MOLESTES), &r08_dialogActor);
                                            end_script();
                                        }
                                        else
                                            script_say_actor(txt(R08_ACT_MMM_SE_PARECE_UN), &r08_dialogActor);
                                    break;
                                    default:
                                        end_script();
                                    break;
                                }
                            break;
                            default:
                                begin_script();
                                switch (rand() % 4)
                                {
                                    case 0:
                                        script_say_actor(txt(R08_ACT_NO_ME_INTERRUMPAS_ESTOY), &r08_dialogActor);
                                    break;
                                    case 1:
                                        script_say_actor(txt(R08_ACT_NO_QUIERO_ESO), &r08_dialogActor);
                                    break;
                                    case 2:
                                        script_say_actor(txt(R08_ACT_ME_ESTAS_DESCONCENTRANDO), &r08_dialogActor);
                                    break;
                                    case 3:
                                        script_say_actor(txt(R08_ACT_NO_ME_DES_TUS), &r08_dialogActor);
                                    break;
                                    case 4:
                                        script_say_actor(txt(R08_ACT_DEJAME_ESTOY_CONCENTRADO_EN), &r08_dialogActor);
                                    break;
                                }
                                end_script();
                            break;
                        }
                    break;
                }
                break;            
            case r08_computer2:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R08_SAY_VAYA_SI_TAMBIEN_HAY));
                                break;
                            case 1:
                                script_say(txt(R08_SAY_VIVA_LA_EDUCACION_PUBLICA));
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
                                script_say(txt(R08_SAY_MMMM_NO));
                                break;
                            case 1:
                                script_say(txt(R08_SAY_DESPUES_DE_TENER_UN));
                            break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                }
                break;            
            case r08_chair:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R08_SAY_OJALA_EN_EL_FUTURO));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;                    
                }
                break;
            case R08_COSTUME_COMPLETE_SCRIPT:
                switch (roomScript.step)
                {
                    case 0:
                        if (is_game_flag(BRAIN_COSTUME_FLAG) &&
                            is_game_flag(SHIRT_COSTUME_FLAG) &&
                            is_game_flag(JEANS_COSTUME_FLAG)
                            )
                        {
                            set_game_flag(NERD_SIDE_FLAG);
                            script_say_actor(txt(R08_ACT_CREO_QUE_YA_TENGO), &r08_dialogActor);
                        }
                        else
                            end_script();
                    break;
                    case 1:
                        script_say_actor(txt(R08_ACT_VOY_A_PREPARARME_EL), &r08_dialogActor);
                    break;
                    case 2:
                        game_fade_out(FADE_SLOW_SPEED);
                        clear_game_flag(NERD_SIDE_FLAG);
                        set_player_position(216, 104);
                        roomScript.step++;
                    break;
                    case 3:
                        script_wait(20);
                        set_game_flag(NERD_COSTUME_FLAG);
                        play_player_animation(ANIM_PLY_SURPRISE);
                    break;
                    case 4:
                        game_fade_in();
                        script_wait(10);
                    break;
                    case 5:
                        script_say_actor(txt(R08_ACT_HA_ESTADO_CHUPADO), &r08_dialogActor);
                    break;
                    case 6:
                        script_wait(6);
                    break;
                    case 7:
                        script_say_actor(txt(R08_ACT_DISFRAZADO_ASI_NADIE_SE), &r08_dialogActor);
                    break;
                    case 8:
                        script_say(txt(R08_SAY_SALTA_A_LA_VISTA));
                    break;
                    case 9:
                        script_play_sound(sd_approved);
                    break;
                    case 10:
                        script_say_actor(txt(R08_ACT_TIENES_LA_ASIGNATURA_APROBAD), &r08_dialogActor);
                        set_game_flag(HISTORY_APPROVED_FLAG);
                    break;
                    case 11:
                        stop_player_animation();
                        script_say(txt(R08_SAY_EMM));
                    break;
                    case 12:
                        script_say(txt(R08_SAY_GRACIAS));
                    break;
                    case 13:
                        if (is_game_flag(MATH_APPROVED_FLAG) && is_game_flag(HISTORY_APPROVED_FLAG) && is_game_flag(PE_APPROVED_FLAG))
                            play_sound(sd_completed);
                        roomScript.step++;
                    break;
                    case 14:
                        if (is_game_flag(MATH_APPROVED_FLAG) && is_game_flag(HISTORY_APPROVED_FLAG) && is_game_flag(PE_APPROVED_FLAG))
                            script_say(txt(R08_SAY_GENIAL_YA_HE_APROBADO));
                        else
                            roomScript.step++;
                    break;
                    case 15:
                        change_player_dir(DIR_RIGHT);
                        script_say(txt(R08_SAY_CASI_QUE_ME_VOY));
                    break;
                    case 16:
                        script_move_player(320, 104);
                    break;
                    case 17:
                        clear_game_flag(NERD_COSTUME_FLAG);
                        set_game_flag(NERD_COSTUME_PLAYING_FLAG);
                        change_room_pos(SCHOOL_ROOM_NUM, 272, 84);
                        roomScript.step++;
                    break;
                    default:
                        end_script();
                    break;
                }
            break;
            case R08_EPILOGUE_SCRIPT:
                switch (roomScript.step)
                {
                    case 0:
                        begin_script();
                        script_say_actor(txt(R08_ACT_VAMOS), &r08_dialogActor);
                    break;
                    case 1:
                        script_wait(10);
                    break;
                    case 2:
                        begin_script();
                        script_say_actor(txt(R08_ACT_MORID_MALDITOS), &r08_dialogActor);
                    break;
                    case 3:
                        script_wait(10);
                    break;
                    case 4:
                        begin_script();
                        script_say_actor(txt(R08_ACT_ODIO_A_TODOS_MIS), &r08_dialogActor);
                    break;
                    case 5:
                        script_wait(10);
                    break;
                    case 6:
                        begin_script();
                        script_say_actor(txt(R08_ACT_OS_ODIO_TANTO_COMO), &r08_dialogActor);
                    break;
                    case 7:
                        script_wait(5);
                    break;
                    case 8:
                        begin_script();
                        script_say_actor(txt(R08_ACT_Y_ODIO_A_LOS), &r08_dialogActor);
                    break;
                    case 9:
                        script_wait(5);
                    break;
                    case 10:
                        begin_script();
                        script_say_actor(txt(R08_ACT_Y_ODIO_A_AQUELLA), &r08_dialogActor);
                    break;
                    case 11:
                        script_wait(5);
                    break;
                    case 12:
                        begin_script();
                        script_say_actor(txt(R08_ACT_UN_DIA_VOY_A), &r08_dialogActor);
                    break;
                    case 13:
                        set_game_flag(NERD_ERROR_FLAG);
                        script_play_sound(sd_w95Error);
                    break;
                    case 14:
                        script_wait(10);
                    break;
                    case 15:
                        set_game_flag(NERD_ERROR_2_FLAG);
                        script_wait(5);
                    break;
                    case 16:
                        script_say_actor(txt(R08_ACT_PERO_SOBRETODO_ODIO_WINDOWS), &r08_dialogActor);
                    break;
                    case 17:
                        script_wait(20);
                    break;
                    default:
                        set_game_flag(END_FINISH_FLAG);
                        end_script();
                    break;
                }
            break;
            case R08_DOOR_CLOSE_SCRIPT:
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
                        clear_game_flag(COMPUTER_DOOR_OPEN_FLAG);
                        roomScript.step++;
                    break;
                    default:
                        change_player_dir(DIR_LEFT);
                        end_script();
                    break;
                }
            break;
        }
    }
}