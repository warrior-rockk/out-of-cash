/*
=========================================================
 Room Number:   04
 Room Name:     04_kitchen
=========================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "engine.h"
#include "room04.h"
#include "lang.h"

//Funtion to return the name of hotspot by color code
void r04_get_hotspot_name(uint8_t colorCode, char *s)
{
    //check the object
    switch(colorCode)
    {
        case r04_corridor:
                strcpy(s, txt(R04_STR_PASILLO));
            break;
        case r04_fridge:
                strcpy(s, txt(R04_STR_NEVERA));
            break;
        case r04_father:
                strcpy(s, txt(R04_STR_PAPA));
            break;
        case r04_trash:
                strcpy(s, txt(R04_STR_PAPELERA));
            break;
        case r04_paper:
                strcpy(s, txt(R04_STR_PAPEL_DE_COCINA));
            break;
        case r04_oven:
                strcpy(s, txt(R04_STR_HORNO));
            break;
        case r04_spatula:
                strcpy(s, txt(R04_STR_ESPATULA));
            break;
        case r04_clock:
                if (!is_game_flag(GOT_CLOCK_FLAG))
                    strcpy(s, txt(R04_STR_RELOJ_DE_COCINA));
                else
                    strcpy(s, "");
            break;
        case r04_oat:
                if (is_game_flag(KITCHEN_CLOSET_OPEN_FLAG) && !is_game_flag(GOT_OAT_FLAG))
                {
                    strcpy(s, txt(R04_STR_CAJA_AVENA));
                    break;
                }
                else
                    strcpy(s, "");
        case r04_closet:
            strcpy(s, txt(R04_STR_ARMARIO));
            break;
        default:
            strcpy(s, "");
    }
}

//function to return default hotspot verb
enum verbs r04_get_default_hotspot_verb(uint8_t colorCode)
{
    //check the object
    switch(colorCode)
    {
        case r04_corridor:
            return GO;
            break;
        case r04_fridge:
            return LOOK;
            break;
        case r04_father:
            return TALK;
            break;
        case r04_trash:
            return LOOK;
            break;
        case r04_paper:
            return LOOK;
            break;
        case r04_oven:
            return LOOK;
            break;
        case r04_spatula:
            return LOOK;
            break;
        case r04_cheesse:
            return LOOK;
            break;
        case r04_clock:
            return LOOK;
            break;
        case r04_oat:
            if (is_game_flag(KITCHEN_CLOSET_OPEN_FLAG) && !is_game_flag(GOT_OAT_FLAG))
            {
                return LOOK;
                break;
            }
        case r04_closet:
            if (!is_game_flag(KITCHEN_CLOSET_OPEN_FLAG))
                return OPEN;
            else
                return CLOSE;
            break;
        default:
            return LOOK;
    }
}

//function to return room object info
tObject* r04_get_object_info(uint8_t numObject)
{
    if (numObject < R04_ROOM_NUM_OBJS)
        return &r04_object[numObject];
    else
        return NULL;
}

//function to init room
void r04_room_init()
{
    r04_dialogActor.talking = false;
    game_fade_in();
}

//global funcion to update room
void r04_room_update()
{
    //update room objects
    r04_update_room_objects();

    //update dialog line selection
    r04_update_dialog_selection();
    
    //update room script
    r04_update_room_script();
}

//update room objects
void r04_update_room_objects()
{
    r04_object[R04_SPATULA_OBJ_ID].active = !is_game_flag(GOT_SPATULA_FLAG);
    r04_object[R04_STARCLOCK_OBJ_ID].active = !is_game_flag(GOT_CLOCK_FLAG);

    r04_object[R04_CLOSETOPEN_OBJ_ID].active = is_game_flag(KITCHEN_CLOSET_OPEN_FLAG);
    r04_object[R04_OAT_OBJ_ID].active = is_game_flag(KITCHEN_CLOSET_OPEN_FLAG) && !is_game_flag(GOT_OAT_FLAG);

    //father actor
    if (r04_dialogActor.talking)
        object_play_animation(&r04_object[R04_FATHER_OBJ_ID], r04d_objIdle, r04_animations, R04_ANIM_FATHER_TALK);
    else if (dialog.active || is_game_flag(FATHER_TALKING_FLAG))
        r04_object[R04_FATHER_OBJ_ID].objId = r04d_objTalk7;
    else
        r04_object[R04_FATHER_OBJ_ID].objId = r04d_objIdle;
}

//update dialog selection
void r04_update_dialog_selection()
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
                        dialog_add(txt(R04_DLG_POR_QUE_SIEMPRE_ESTAS), 1);
                        dialog_add(txt(R04_DLG_POR_QUE_HAY_UNA), 1);
                        if (!is_game_flag(FATHER_SAY_MONEY_FLAG))
                            dialog_add(txt(R04_DLG_TENGO_QUE_PEDIRTE_UNA), 2);
                        else if (!is_game_flag(MATH_APPROVED_FLAG) || !is_game_flag(HISTORY_APPROVED_FLAG) || !is_game_flag(PE_APPROVED_FLAG))
                            dialog_add(txt(R04_DLG_QUE_TENIA_QUE_HACER), 4);
                        else
                            dialog_add(txt(R04_DLG_YA_HE_APROBADO_TODO), 0);
                        dialog_add(txt(R04_DLG_DA_IGUAL), 0);
                    break;
                    case 2:
                        dialog_add(txt(R04_DLG_HAY_UN_CONCIERTO_AL), 3);
                        dialog_add(txt(R04_DLG_ME_DAS_PASTA_VIEJO), 2);
                        dialog_add(txt(R04_DLG_EN_REALIDAD_NO_ERA), 1);
                    break;
                    case 3:
                        dialog_add(txt(R04_DLG_VAAA_PORFAVOR_ME_HACE), 4);
                        dialog_add(txt(R04_DLG_DE_VERDAD_NO_QUIERES), 4);
                        dialog_add(txt(R04_DLG_VENGAA_HARE_LO_QUE), 4);
                    break;
                    case 4:
                        dialog_add(txt(R04_DLG_PERO_ES_QUE_LAS), 4);
                        dialog_add(txt(R04_DLG_PERO_ES_QUE_HISTORIA), 4);
                        dialog_add(txt(R04_DLG_EDUCACION_FISICA_PARA_QUE), 4);
                        dialog_add(txt(R04_DLG_PUES_VAYA_ROLLO), 1);
                    break;
                }
            break;
        }
    }
}

//update room script
void r04_update_room_script()
{
    //if script active is room script type
    if (roomScript.active && roomScript.type == ROOM_SCRIPT_TYPE)
    {
        //sequence actions
        switch (roomScript.object)
        {
            case r04_corridor:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R04_SAY_POR_ESA_PUERTA_SE));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                    case GO:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_move_player_to_target();
                                break;
                            case 1:
                                change_room_pos(CORRIDOR_ROOM_NUM, 221, 118);
                                end_script();
                                break;
                        }
                    break;                    
                }
                break;            
            case r04_fridge:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R04_SAY_LA_NEVERA_DE_LA));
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
                                script_say(txt(R04_SAY_NO_TENGO_HAMBRE));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                }
                break;            
            case r04_father:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R04_SAY_CREO_QUE_TENGO_MAS));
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
                                if (is_game_flag(GOT_MONEY_FLAG))
                                {
                                    script_say(txt(R04_SAY_YA_TENGO_EL_DINERO));
                                    end_script();
                                }
                                else
                                    script_move_player(97, 109);
                                break;
                            case 1:
                                change_player_dir(DIR_RIGHT);
                                script_say(txt(R04_SAY_EJEM_PAPA));
                            break;
                            default:
                                script_start_dialog(1);                                
                                end_script();
                                break;
                        }
                    break;
                    case GIVE:
                    case USE_WITH:
                        switch (roomScript.invObject)
                        {
                            case id_califications:
                                switch (roomScript.step)
                                {
                                    case 0:
                                        begin_script();
                                        set_game_flag(FATHER_TALKING_FLAG);
                                        if (is_game_flag(FATHER_SAY_MONEY_FLAG))
                                            script_say_actor(txt(R04_ACT_VEAMOS), &r04_dialogActor);
                                        else
                                        {
                                            script_say(txt(R04_SAY_UF_MEJOR_DEBERIA_HABLAR));
                                            end_script();
                                        }
                                    break;
                                    case 1:
                                        if (!is_game_flag(MATH_APPROVED_FLAG) ||
                                            !is_game_flag(HISTORY_APPROVED_FLAG) ||
                                            !is_game_flag(PE_APPROVED_FLAG))
                                            roomScript.step++;
                                        else
                                            start_script(R04_ALL_APPROVED_SCRIPT);
                                    break;
                                    case 2:
                                        script_say_actor(txt(R04_ACT_TODAVIA_TIENES_QUE_APROBAR), &r04_dialogActor);
                                    break;
                                    case 3:
                                        if (!is_game_flag(MATH_APPROVED_FLAG))
                                            script_say_actor(txt(R04_ACT_MATEMATICAS), &r04_dialogActor);
                                        else
                                            roomScript.step++;
                                    break;
                                    case 4:
                                        if (!is_game_flag(HISTORY_APPROVED_FLAG))
                                        {
                                            if (!is_game_flag(PE_APPROVED_FLAG))
                                                script_say_actor(txt(R04_ACT_HISTORIA), &r04_dialogActor);
                                            else
                                                script_say_actor(txt(R04_ACT_E_HISTORIA), &r04_dialogActor);
                                        }
                                        else
                                            roomScript.step++;
                                    break;
                                    case 5:
                                        if (!is_game_flag(PE_APPROVED_FLAG))
                                        {
                                            if (is_game_flag(MATH_APPROVED_FLAG) && is_game_flag(HISTORY_APPROVED_FLAG))
                                                script_say_actor(txt(R04_ACT_EDUCACION_FISICA), &r04_dialogActor);
                                            else
                                                script_say_actor(txt(R04_ACT_Y_EDUCACION_FISICA), &r04_dialogActor);
                                        }
                                        else
                                            roomScript.step++;
                                    break;
                                    case 6:
                                        script_say_actor(txt(R04_ACT_HASTA_QUE_NO_LO), &r04_dialogActor);
                                        end_script();
                                    break;
                                    default:
                                        clear_game_flag(FATHER_TALKING_FLAG);
                                        end_script();
                                    break;
                                }
                            break;
                            default:
                                begin_script();
                                switch (rand() % 4)
                                {
                                    case 0:
                                        script_say_actor(txt(R04_ACT_HIJO_GUARDA_TUS_COSAS), &r04_dialogActor);
                                    break;
                                    case 1:
                                        script_say_actor(txt(R04_ACT_ESTOY_LEYENDO_NO_ME), &r04_dialogActor);
                                    break;
                                    case 2:
                                        script_say_actor(txt(R04_ACT_NO_QUIERO_NADA_DE), &r04_dialogActor);
                                    break;
                                    case 3:
                                        script_say_actor(txt(R04_ACT_MUY_BONITO_PERO_PARA), &r04_dialogActor);
                                    break;
                                    case 4:
                                        script_say_actor(txt(R04_ACT_NO_MOLESTES_HIJO), &r04_dialogActor);
                                    break;
                                }
                                end_script();
                            break;
                        }
                    break;
                }
                break;            
            case r04_trash:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R04_SAY_LA_PAPELERA_DONDE_TIRAMOS));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                    case TAKE:
                    case OPEN:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R04_SAY_ESTA_VACIA));
                                break;
                            default:
                                script_say(txt(R04_SAY_ACABO_DE_TIRAR_LA));
                                end_script();
                                break;
                        }
                    break;
                }
                break;            
            case r04_paper:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R04_SAY_UN_ROLLO_DE_PAPEL));
                                break;
                            case 1:
                                script_say(txt(R04_SAY_QUE_RARO_QUE_ESTE));
                            break;
                            default:
                                end_script();
                            break;
                        }
                    break;
                }
                break;            
            case r04_oven:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R04_SAY_MMM_AUN_HUELE_A));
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
                                script_say(txt(R04_SAY_SI_TUVIERA_HAMBRE_ME));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                    case USE_WITH:
                        switch (roomScript.invObject)
                        {
                            case id_starClock:
                                begin_script();
                                script_say(txt(R04_SAY_SI_PRETENDIAS_CARBONIZAR_EL));
                                end_script();
                            break;
                            case id_brain:
                                begin_script();
                                script_say(txt(R04_SAY_SI_PRETENDIAS_CARBONIZAR_EL_2));
                                end_script();
                            break;
                        }
                    break;
                }
                break;            
            case r04_spatula:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R04_SAY_UNA_ESPATULA_PARA_REPOSTERIA));
                            break;
                            case 1:
                                script_say(txt(R04_SAY_SIRVE_PARA_EXTENDER_EL));
                            break;
                            default:
                                script_say(txt(R04_SAY_O_CUALQUIER_COSA_VISCOSA));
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
                                    script_take_object(&r04_object[R04_SPATULA_OBJ_ID].active, GOT_SPATULA_FLAG, id_spatula);
                                default:
                                    end_script();
                                    break;
                            }
                    break;
                }
                break;
            case r04_clock:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R04_SAY_UN_ESTUPIDO_RELOJ_DE));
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
                                    script_move_player_to_target();
                                    break;
                                case 1:
                                    script_take_object(&r04_object[R04_STARCLOCK_OBJ_ID].active, GOT_CLOCK_FLAG, id_starClock);
                                default:
                                    end_script();
                                    break;
                            }
                    break;
                }
                break;
            case r04_oat:
                if (is_game_flag(KITCHEN_CLOSET_OPEN_FLAG) && !is_game_flag(GOT_OAT_FLAG))
                {
                    switch(roomScript.verb)
                    {
                        case LOOK:
                            switch (roomScript.step)
                            {
                                case 0:
                                    begin_script();
                                    script_say(txt(R04_SAY_UNA_CAJA_DE_COPOS));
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
                                    script_take_object(&r04_object[R04_OAT_OBJ_ID].active, GOT_OAT_FLAG, id_oat);
                                    end_script();
                                break;
                                default:
                                    end_script();
                                    break;
                            }
                        break;
                    }
                    break;
                }
            case r04_closet:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R04_SAY_UN_ARMARIO_DE_LA));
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
                                if (is_game_flag(KITCHEN_CLOSET_OPEN_FLAG))
                                {
                                    script_say(txt(R04_SAY_YA_ESTA_ABIERTO));
                                    end_script();
                                }
                                else
                                    script_move_player(131, 86);
                                break;
                            case 1:
                                change_player_dir(DIR_RIGHT);
                                script_play_sound(sd_closetOpen);
                            break;
                            case 2:
                                script_player_take_state();
                                break;
                            default:
                                set_game_flag(KITCHEN_CLOSET_OPEN_FLAG);
                                end_script();
                                break;
                        }
                    break;
                    case CLOSE:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                if (!is_game_flag(KITCHEN_CLOSET_OPEN_FLAG))
                                {
                                    script_say(txt(R04_SAY_YA_ESTA_CERRADO));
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
                            default:
                                clear_game_flag(KITCHEN_CLOSET_OPEN_FLAG);
                                end_script();
                                break;
                        }

                }
            break;
            case R04_ALL_APPROVED_SCRIPT:
                switch (roomScript.step)
                {
                    case 0:
                        set_game_flag(FATHER_TALKING_FLAG);
                        script_say_actor(txt(R04_ACT_MUY_BIEN_HIJO), &r04_dialogActor);
                    break;
                    case 1:
                        script_say_actor(txt(R04_ACT_AL_FINAL_CON_TRABAJO), &r04_dialogActor);
                    break;
                    case 2:
                        script_say_actor(txt(R04_ACT_AQUI_TIENES_EL_DINERO), &r04_dialogActor);
                    break;
                    case 3:
                        play_sound(sd_money);
                        script_combine_inv_object(id_califications, 0, id_money);
                    break;
                    case 4:
                        script_say(txt(R04_SAY_PERO_PAPA_AQUI_SOLO));
                    break;
                    case 5:
                        script_say(txt(R04_SAY_LA_ENTRADA_DEL_CONCIERTO));
                    break;
                    case 6:
                        script_say_actor(txt(R04_ACT_HIJO_TOMA_LO_QUE), &r04_dialogActor);
                    break;
                    case 7:
                        script_say(txt(R04_SAY_SERA_HIJOP));                        
                    break;
                    case 8:
                        script_say_actor(txt(R04_ACT_ESA_BOCA), &r04_dialogActor);
                        set_game_flag(GOT_MONEY_FLAG);
                    break;
                    default:
                        clear_game_flag(FATHER_TALKING_FLAG);
                        end_script();
                    break;
                }
            break;
        }
    }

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
            //1 digit for dialog id, 2 digit for dialog node and 1 digit for selLinef
            switch (((dialog.dialogId - 1) * 1000) + ((dialog.node - 1) * 100) + dialog.selLine)
            {

                case 1:
                    switch (roomScript.step)
                    {
                        case 1:
                            script_say_actor(txt(R04_ACT_EN_LA_VIDA_HAY), &r04_dialogActor);
                        break;
                        case 2:
                            script_say_actor(txt(R04_ACT_Y_EL_PERIODICO_ES), &r04_dialogActor);
                        break;
                        case 3:
                            script_say_actor(txt(R04_ACT_Y_NO_DE_ESAS), &r04_dialogActor);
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
                            script_say_actor(txt(R04_ACT_SI_TE_LO_DIJERA), &r04_dialogActor);
                        break;
                        case 2:
                            script_say_actor(txt(R04_ACT_ADEMAS_NO_LO_SE), &r04_dialogActor);
                        break;
                        case 3:
                            script_say_actor(txt(R04_ACT_ESO_LO_LLEVA_TU), &r04_dialogActor);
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
                            if (is_game_flag(MATH_APPROVED_FLAG) && is_game_flag(HISTORY_APPROVED_FLAG) && is_game_flag(PE_APPROVED_FLAG))
                            {
                                script_say_actor(txt(R04_ACT_HASTA_QUE_NO_VEA), &r04_dialogActor);
                            }
                            else if (is_game_flag(FATHER_SAY_MONEY_FLAG))
                                script_say_actor(txt(R04_ACT_APRUEBA_MATEMATICAS_HISTORIA), &r04_dialogActor);
                            else
                                roomScript.step++;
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
                            script_say(txt(R04_SAY_ES_DE_MI_GRUPO));
                        break;
                        case 2:
                            script_say(txt(R04_SAY_ACABAN_DE_SACAR_DISCO));
                        break;
                        case 3:
                            script_say(txt(R04_SAY_EL_PROBLEMA_ES_QUE));
                        break;
                        case 4:
                            script_say(txt(R04_SAY_SERIAS_EL_MEJOR_PADRE));
                        break;
                        case 5:
                            script_say_actor(txt(R04_ACT_NI_LO_SUENES), &r04_dialogActor);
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
                            script_say_actor(txt(R04_ACT_MODERA_TU_LENGUAJE_JOVENZUEL), &r04_dialogActor);
                        break;
                        default:
                            script_next_dialog_node();
                            end_script();
                        break;
                    }
                    break;
                case 201:
                case 202:
                case 203:
                    switch (roomScript.step)
                    {
                        case 1:
                            script_say_actor(txt(R04_ACT_MMMM), &r04_dialogActor);
                        break;
                        case 2:
                            script_say_actor(txt(R04_ACT_VAMOS_A_HACER_UN), &r04_dialogActor);
                        break;
                        case 3:
                            script_say_actor(txt(R04_ACT_SI_APRUEBAS_LAS_ASIGNATURAS), &r04_dialogActor);
                        break;
                        case 4:
                            script_say_actor(txt(R04_ACT_PARA_ELLO_TENDRAS_QUE), &r04_dialogActor);
                            set_game_flag(FATHER_SAY_MONEY_FLAG);
                        break;
                        default:
                            script_next_dialog_node();
                            end_script();
                        break;
                    }
                break;
                case 301:
                    switch (roomScript.step)
                    {
                        case 1:
                            script_say_actor(txt(R04_ACT_ES_TU_OBLIGACION_APRENDER), &r04_dialogActor);
                        break;
                        default:
                            script_next_dialog_node();
                            end_script();
                        break;
                    }
                break;
                case 302:
                    switch (roomScript.step)
                    {
                        case 1:
                            script_say_actor(txt(R04_ACT_PARA_AFRONTAR_EL_FUTURO), &r04_dialogActor);
                        break;
                        default:
                            script_next_dialog_node();
                            end_script();
                        break;
                    }
                break;
                case 303:
                    switch (roomScript.step)
                    {
                        case 1:
                            script_say_actor(txt(R04_ACT_HIJO), &r04_dialogActor);
                        break;
                        case 2:
                            script_say_actor(txt(R04_ACT_EDUCACION_FISICA_ES_UNA), &r04_dialogActor);
                        break;
                        case 3:
                            script_say_actor(txt(R04_ACT_ADEMAS_TE_ESTAS_PONIENDO), &r04_dialogActor);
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
}
