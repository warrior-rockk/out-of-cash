/*
=========================================================
 Room Number:   11
 Room Name:     11_PEOffice
=========================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "engine.h"
#include "room11.h"
#include "lang.h"

//Funtion to return the name of hotspot by color code
void r11_get_hotspot_name(uint8_t colorCode, char *s)
{
    //check the object
    switch(colorCode)
    {
        case r11_door:
                strcpy(s, txt(R11_STR_PUERTA));
            break;
        case r11_earthGlobe:
                strcpy(s, txt(R11_STR_BOLA_DEL_MUNDO));
            break;
        case r11_things:
                strcpy(s, txt(R11_STR_COSAS));
            break;
        case r11_cup:
                strcpy(s, txt(R11_STR_TAZA));
            break;
        case r11_teacher:
                strcpy(s, txt(R11_STR_PROFESOR));
            break;
        default:
            strcpy(s, "");
    }
}

//function to return default hotspot verb
enum verbs r11_get_default_hotspot_verb(uint8_t colorCode)
{
    //check the object
    switch(colorCode)
    {
        case r11_door:
            return GO;
            break;
        case r11_earthGlobe:
            return LOOK;
            break;
        case r11_things:
            return LOOK;
            break;
        case r11_cup:
            return LOOK;
            break;
        case r11_teacher:
            return TALK;
            break;
        default:
            return LOOK;
    }
}

//function to return room object info
tObject* r11_get_object_info(uint8_t numObject)
{
    if (numObject < R11_ROOM_NUM_OBJS)
        return &r11_object[numObject];
    else
        return NULL;
}

//function to init room
void r11_room_init()
{
    r11_dialogActor.talking = false;
    if (is_game_flag(PEOFFICE_DOOR_OPEN_FLAG))
        start_script(R11_DOOR_CLOSE_SCRIPT);
        
    game_fade_in();
}

//global funcion to update room
void r11_room_update()
{
    //update room objects
    r11_update_room_objects();

    //update dialog line selection
    r11_update_dialog_selection();
    
    //update room script
    r11_update_room_script();
}

//update room objects
void r11_update_room_objects()
{
    //teacher object
    if (r11_dialogActor.talking)
        object_play_animation(&r11_object[R11_TEACHER_OBJ_ID], r11d_objTalk7, r11_animations, R11_ANIM_TALK);
    else if (dialog.active)
        object_play_animation(&r11_object[R11_TEACHER_OBJ_ID], r11d_objTalk7, r11_animations, R11_ANIM_IDLE);
    else
        object_play_animation(&r11_object[R11_TEACHER_OBJ_ID], r11d_objReading1, r11_animations, R11_ANIM_READING);

    r11_object[R11_PLY_BACK_OAT_OBJ_ID].active = is_game_flag(APPLIED_OAT_FLAG);

    if (is_game_flag(SHOW_DISEASE_FLAG))
    {
        start_script(R11_SHOW_DISEASE_SCRIPT);
        clear_game_flag(SHOW_DISEASE_FLAG);
    }

    r11_object[R11_DOOR_OBJ_ID].active      = is_game_flag(PEOFFICE_DOOR_OPEN_FLAG);
}

//update dialog selection
void r11_update_dialog_selection()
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
                        dialog_add(txt(R11_DLG_NO_PODRIA_APROBARME_LA),2);
                        dialog_add(txt(R11_DLG_POR_QUE_LA_EDUCACION),1);
                        dialog_add(txt(R11_DLG_SALUDOS_DE_MCCLANE), 0);
                    break;
                    case 2:
                        dialog_add(txt(R11_DLG_PERO_ES_QUE_ODIO),2);
                        dialog_add(txt(R11_DLG_10_LARGOS_PERO_QUIEN),2);
                        dialog_add(txt(R11_DLG_AH_PERO_TENEMOS_PISCINA), 2);
                        if (!is_game_flag(INFO_SPORT_WORK_FLAG))
                            dialog_add(txt(R11_DLG_Y_NO_HAY_OTRA), 2);
                        else
                            dialog_add(txt(R11_DLG_QUE_DECIA_DE_UNA), 2);
                        dialog_add(txt(R11_DLG_ENTONCES_TENGO_QUE_SUPERAR), 2);
                        dialog_add(txt(R11_DLG_BAH_EL_AGUA_PARA), 1);
                    break;
                    case 4:
                        dialog_add(txt(R11_DLG_NO_TENGO_DINERO),1);
                        dialog_add(txt(R11_DLG_NO_ME_INTERESA_GRACIAS), 0);
                    break;
                    
                }
            break;
        }
    }
}

//update room script
void r11_update_room_script()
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
                            script_say_actor(txt(R11_ACT_JOVEN_YA_SABE_DE), &r11_dialogActor);
                        break;
                        case 2:
                            script_say_actor(txt(R11_ACT_TODOS_LOS_ALUMNOS_TIENEN), &r11_dialogActor);
                        break;
                        case 3:
                            script_say_actor(txt(R11_ACT_LA_PRUEBA_CONSISTE_EN), &r11_dialogActor);
                        break;
                        case 4:
                            script_say_actor(txt(R11_ACT_Y_USTED_HASTA_EL), &r11_dialogActor);
                        break;
                        default:
                            script_next_dialog_node();
                            end_script();
                        break;
                    }
                break;
                case 2:
                    switch (roomScript.step)
                    {
                        case 1:
                            script_say_actor(txt(R11_ACT_EL_TRABAJO_DURO_Y), &r11_dialogActor);
                        break;
                        case 2:
                            script_say_actor(txt(R11_ACT_SON_DE_LOS_VALORES), &r11_dialogActor);
                        break;
                        case 3:
                            script_say_actor(txt(R11_ACT_ADEMAS_SE_ESTA_PONIENDO), &r11_dialogActor);
                        break;
                        default:
                            script_next_dialog_node();
                            end_script();
                        break;
                    }
                break;
                case 3:
                    switch (roomScript.step)
                    {
                        case 1:
                            script_say_actor(txt(R11_ACT_MAC_QUIEN), &r11_dialogActor);
                        break;
                        default:
                            script_next_dialog_node();
                            end_script();
                        break;
                    }
                break;
                case 101:
                    switch (roomScript.step)
                    {
                        case 1:
                            script_say_actor(txt(R11_ACT_Y_YO_ODIO_A), &r11_dialogActor);
                        break;
                        case 2:
                            script_say_actor(txt(R11_ACT_Y_POR_SI_NO), &r11_dialogActor);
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
                            script_say_actor(txt(R11_ACT_HEMOS_ESTADO_PRACTICANDO_LAR), &r11_dialogActor);
                        break;
                        case 2:
                            script_say_actor(txt(R11_ACT_Y_TODOS_LOS_ALUMNOS), &r11_dialogActor);
                        break;
                        case 3:
                            script_say_actor(txt(R11_ACT_SIEMPRE_CLARO_QUE_HAYA), &r11_dialogActor);
                        break;
                        case 4:
                            script_say(txt(R11_SAY_EMM_YA));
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
                            script_say_actor(txt(R11_ACT_LA_DISCIPLINA_Y_TRABAJO), &r11_dialogActor);
                        break;
                        case 2:
                            script_say_actor(txt(R11_ACT_DESDE_LA_FINANCIACION_DE), &r11_dialogActor);
                        break;
                        case 3:
                            script_say_actor(txt(R11_ACT_HASTA_LA_LUJOSA_SALA), &r11_dialogActor);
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
                            if (!is_game_flag(INFO_SPORT_WORK_FLAG))
                                script_say_actor(txt(R11_ACT_NO_YA_LO_SABE), &r11_dialogActor);
                            else
                                roomScript.step = 5;
                        break;
                        case 2:
                            script_say_actor(txt(R11_ACT_TODOS_LOS_ALUMNOS_DEBEN), &r11_dialogActor);
                        break;
                        case 3:
                            script_say_actor(txt(R11_ACT_A_NO_SER), &r11_dialogActor);
                        break;
                        case 4:
                            script_say(txt(R11_SAY_A_NO_SER));
                        break;
                        case 5:
                            if (!is_game_flag(INFO_SPORT_WORK_FLAG))
                                script_say_actor(txt(R11_ACT_A_NO_SER_QUE), &r11_dialogActor);
                            else
                                script_say_actor(txt(R11_ACT_ES_POSIBLE_NO_REALIZAR), &r11_dialogActor);
                        break;
                        case 6:
                            script_say_actor(txt(R11_ACT_EN_ESE_CASO_EL), &r11_dialogActor);
                            set_game_flag(INFO_SPORT_WORK_FLAG);
                        break;
                        default:
                            script_next_dialog_node();
                            end_script();
                        break;
                    }
                break;
                case 105:
                    switch (roomScript.step)
                    {
                        case 1:
                            script_say_actor(txt(R11_ACT_NO_DIGA_TONTERIAS), &r11_dialogActor);
                        break;
                        case 2:
                            script_say_actor(txt(R11_ACT_EN_LAS_VERDADERAS_AVENTURAS), &r11_dialogActor);
                        break;
                        case 3:
                            script_say_actor(txt(R11_ACT_ESO_VA_CONTRA_LA), &r11_dialogActor);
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
            case r11_door:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R11_SAY_ES_LA_PUERTA_QUE));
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
                                set_game_flag(PEOFFICE_DOOR_OPEN_FLAG);
                                roomScript.hsY = get_player_pos_y();
                                script_player_take_state();
                            break;
                            default:
                                change_room_pos(SCHOOL_ROOM_NUM, 901, 84);
                                end_script();
                            break;
                        }
                    break;
                }
                break;            
            case r11_earthGlobe:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R11_SAY_NUESTRO_PEQUENO_Y_PALIDO));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;                    
                }
                break;            
            case r11_things:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R11_SAY_COSAS_VARIAS_QUE_PERTENECEN));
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
                                script_say(txt(R11_SAY_NO_PIENSO_TOCAR_LAS));
                                break;
                            default:
                                script_say(txt(R11_SAY_SOLO_ME_FALTARIA_ENFADARLO));
                                end_script();
                                break;
                        }
                    break;
                }
                break;            
            case r11_cup:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R11_SAY_ESPERABA_QUE_FUERA_LA));
                                break;
                            default:
                                script_say(txt(R11_SAY_PERO_SOLO_ES_UNA));
                                end_script();
                                break;
                        }
                    break;
                    case TAKE:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R11_SAY_PARECE_UN_BUEN_OBJETO));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                }
                break;            
            case r11_teacher:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R11_SAY_ESTE_PROFESOR_PARECE_MAS));
                                break;
                            default:
                                script_say(txt(R11_SAY_YIPPEE_KI_YAY_MOTHERFUCKER));
                                end_script();
                                break;
                        }
                    break;
                    case TALK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                if (is_game_flag(PE_APPROVED_FLAG))
                                {
                                    script_say(txt(R11_SAY_AHORA_QUE_YA_HE));
                                    end_script();
                                }
                                else
                                    script_move_player(136, 106);
                            break;
                            case 1:
                                change_player_dir(DIR_RIGHT);
                                script_say(txt(R11_SAY_DISCULPE_PROFESOR));
                            break;
                            case 2:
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
                            case id_bookSheets:
                                switch (roomScript.step)
                                {
                                    case 0:
                                        begin_script();
                                        if (!is_game_flag(SPORT_WORK_FLAG))
                                            script_say_actor(txt(R11_ACT_NO_SE_PORQUE_ME), &r11_dialogActor);
                                        else
                                            script_say_actor(txt(R11_ACT_ESTA_NO_ES_MANERA), &r11_dialogActor);
                                    break;
                                    default:
                                        end_script();
                                    break;
                                }
                            break;
                            case id_fullFolder:
                                switch (roomScript.step)
                                {
                                    case 0:
                                        begin_script();
                                        if (!is_game_flag(SPORT_WORK_FLAG))
                                        {
                                            script_say_actor(txt(R11_ACT_SOLO_LAS_PERSONAS_QUE), &r11_dialogActor);
                                            end_script();
                                        }
                                        else
                                            script_move_player(140, 106);
                                    break;
                                    case 1:
                                        change_player_dir(DIR_RIGHT);
                                        script_say(txt(R11_SAY_DISCULPE_PROFESOR));
                                    break;
                                    case 2:
                                        script_say(txt(R11_SAY_AQUI_TIENE_EL_TRABAJO));
                                    break;
                                    case 3:
                                        script_move_player(165, 106);
                                    break;
                                    case 4:
                                        object_play_animation(&r11_object[R11_TEACHER_OBJ_ID], r11d_objTalk7, r11_animations, R11_ANIM_TAKE);
                                        script_player_take_state();
                                    break;
                                    case 5:
                                        script_remove_inv_object(id_fullFolder);
                                    break;
                                    case 6:
                                        roomScript.step++;
                                    break;
                                    case 7:
                                        roomScript.step++;
                                    break;
                                    case 8:
                                        script_say_actor(txt(R11_ACT_MUY_BIEN_MUY_BUEN), &r11_dialogActor);
                                    break;
                                    case 9:
                                        script_say_actor(txt(R11_ACT_TIENE_USTED_LA_ASIGNATURA), &r11_dialogActor);
                                    break;
                                    case 10:
                                        script_say_actor(txt(R11_ACT_Y_QUE_SE_MEJORE), &r11_dialogActor);
                                        set_game_flag(PE_APPROVED_FLAG);
                                    break;
                                    case 11:
                                        if (is_game_flag(MATH_APPROVED_FLAG) && is_game_flag(HISTORY_APPROVED_FLAG) && is_game_flag(PE_APPROVED_FLAG))
                                            play_sound(sd_completed);
                                        roomScript.step++;
                                    break;
                                    case 12:
                                        if (is_game_flag(MATH_APPROVED_FLAG) && is_game_flag(HISTORY_APPROVED_FLAG) && is_game_flag(PE_APPROVED_FLAG))
                                            script_say(txt(R11_SAY_GENIAL_YA_HE_APROBADO));
                                        else
                                            script_play_sound_wait(sd_approved);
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
                                        script_say_actor(txt(R11_ACT_NO_ME_INTERRUMPA_ESTOY), &r11_dialogActor);
                                    break;
                                    case 1:
                                        script_say_actor(txt(R11_ACT_NO_SE_PORQUE_ME_2), &r11_dialogActor);
                                    break;
                                    case 2:
                                        script_say_actor(txt(R11_ACT_NO_GRACIAS), &r11_dialogActor);
                                    break;
                                    case 3:
                                        script_say_actor(txt(R11_ACT_NO_LE_HE_PEDIDO), &r11_dialogActor);
                                    break;
                                    case 4:
                                        script_say_actor(txt(R11_ACT_ESO_PARA_USTED), &r11_dialogActor);
                                    break;
                                }
                                end_script();
                            break;
                        }
                    break;
                }
                break;
            case R11_SHOW_DISEASE_SCRIPT:
                switch (roomScript.step)
                {
                    case 0:
                        begin_script();
                        object_pos_on_player(&r11_object[R11_PLY_BACK_OAT_OBJ_ID]);
                        change_player_dir(DIR_BACK);
                        script_say(txt(R11_SAY_EMM_PROFESOR));
                    break;
                    case 1:
                        script_say(txt(R11_SAY_ME_TEMO_QUE_NO));
                        object_play_animation(&r11_object[R11_TEACHER_OBJ_ID], r11d_objTalk7, r11_animations, R11_ANIM_SURPRISE);
                    break;
                    case 2:
                        object_play_animation(&r11_object[R11_TEACHER_OBJ_ID], r11d_objTalk7, r11_animations, R11_ANIM_SURPRISE);
                        script_say(txt(R11_SAY_ME_HA_SALIDO_UNA));
                    break;
                    case 3:
                        script_say_actor(txt(R11_ACT_DESDE_LUEGO_HIJO_NO), &r11_dialogActor);
                    break;
                    case 4:
                        script_say_actor(txt(R11_ACT_ESO_NO_TIENE_BUENA), &r11_dialogActor);
                    break;
                    case 5:
                        script_say_actor(txt(R11_ACT_Y_NO_SE_PREOCUPE), &r11_dialogActor);
                    break;
                    case 6:
                        script_say_actor(txt(R11_ACT_ENTREGUEME_UN_TRABAJO_SOBRE), &r11_dialogActor);
                    break;
                    case 7:
                        change_player_dir(DIR_RIGHT);
                        clear_game_flag(APPLIED_OAT_FLAG);
                        script_play_player_animation(ANIM_PLY_END_OAT);
                    break;
                    default:
                        set_game_flag(SPORT_WORK_FLAG);
                        end_script();
                    break;
                }
            break;
            case R11_DOOR_CLOSE_SCRIPT:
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
                        clear_game_flag(PEOFFICE_DOOR_OPEN_FLAG);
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