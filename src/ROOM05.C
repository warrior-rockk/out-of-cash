/*
=========================================================
 Room Number:   05
 Room Name:     05_stationery
=========================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "engine.h"
#include "room05.h"
#include "lang.h"

//Funtion to return the name of hotspot by color code
void r05_get_hotspot_name(uint8_t colorCode, char *s)
{
    //check the object
    switch(colorCode)
    {
        case r05_door:
                strcpy(s, txt(R05_STR_PUERTA));
            break;
        case r05_folders:
                strcpy(s, txt(R05_STR_CARPETAS));
            break;
        case r05_stationeryMaterial:
                strcpy(s, txt(R05_STR_MATERIAL_PAPELERIA));
            break;
        case r05_photocopies:
            if (!r05_object[R05_PHOTOCOPY_OBJ_ID].active)
                strcpy(s, "");
            else
                strcpy(s, txt(R05_STR_FOTOCOPIAS));
            break;
        case r05_paper:
            if (r05_object[R05_SHEETS_OBJ_ID].active || r05_object[R05_SHEETSPHOTO_OBJ_ID].active)
                strcpy(s, txt(R05_STR_PAPEL));
            else
                strcpy(s, "");
            break;
        case r05_printer:
                strcpy(s, txt(R05_STR_IMPRESORA));
            break;    
        case r05_cartridge:
            if (is_game_flag(FULL_CARTRIDGE_NOT_ON_PRINTER_FLAG) && !is_game_flag(EMPTY_CARTRIDGE_ON_PRINTER_FLAG))
                strcpy(s, "");
            else
                strcpy(s, txt(R05_STR_CARTUCHO));
            break;
        case r05_printedPaper:
            if (is_game_flag(PRINTED_SCHOOL_SCHEDULE_FLAG) ||
                is_game_flag(PRINTED_SCHOOL_SCHEDULE_PHOTO_FLAG) ||
                is_game_flag(PRINTED_PHOTOCOPY_FLAG) ||
                is_game_flag(PRINTED_SHEET_FLAG))
                strcpy(s, txt(R05_STR_PAPEL_IMPRESO));
            else
                strcpy(s, "");
            break;
        case r05_mouse:
                strcpy(s, txt(R05_STR_RATON));
            break;
        case r05_monitor:
                strcpy(s, txt(R05_STR_MONITOR));
            break;
        case r05_employee:
            strcpy(s, txt(R05_STR_DEPENDIENTE));
            break;
        default:
            strcpy(s, "");
    }
}

//function to return default hotspot verb
enum verbs r05_get_default_hotspot_verb(uint8_t colorCode)
{
    //check the object
    switch(colorCode)
    {
        case r05_door:
            return GO;
            break;
        case r05_folders:
            return LOOK;
            break;
        case r05_stationeryMaterial:
            return LOOK;
            break;
        case r05_photocopies:
            return LOOK;
            break;
        case r05_paper:
            return LOOK;
            break;
        case r05_cartridge:
            return LOOK;
            break;
        case r05_printer:
            return LOOK;
            break;
        case r05_printedPaper:
            return LOOK;
            break;
        case r05_mouse:
            return LOOK;
            break;
        case r05_monitor:
            return LOOK;
            break;
        case r05_employee:
            return TALK;
            break;
        default:
            return LOOK;
    }
}

//function to return room object info
tObject* r05_get_object_info(uint8_t numObject)
{
    if (numObject < R05_ROOM_NUM_OBJS)
        return &r05_object[numObject];
    else
        return NULL;
}

//function to init room
void r05_room_init()
{
    r05_dialogActor.talking = false;
    start_script(R05_WELLCOME_SCRIPT);
    game_fade_in();
}

//global funcion to update room
void r05_room_update()
{
    //update room objects
    r05_update_room_objects();

    //update dialog line selection
    r05_update_dialog_selection();
    
    //update room script
    r05_update_room_script();
}

//update room objects
void r05_update_room_objects()
{
    r05_object[R05_PHOTOCOPY_OBJ_ID].active = !is_game_flag(GOT_PHOTOCOPY_STOLEN_FLAG) && !is_game_flag(PHOTOCOPY_ON_PRINTER_FLAG) && !is_game_flag(USED_PHOTOCOPY_FLAG);
    r05_object[R05_SHEETS_OBJ_ID].active = !is_game_flag(SHEETS_NOT_ON_PRINTER_FLAG);
    r05_object[R05_SHEETSPHOTO_OBJ_ID].active = is_game_flag(PHOTOCOPY_ON_PRINTER_FLAG) && !is_game_flag(USED_PHOTOCOPY_FLAG);
    r05_object[R05_CARTRIDGEFULL_OBJ_ID].active = !is_game_flag(FULL_CARTRIDGE_NOT_ON_PRINTER_FLAG);
    r05_object[R05_CARTRIDGEEMPTY_OBJ_ID].active = is_game_flag(EMPTY_CARTRIDGE_ON_PRINTER_FLAG);
    
    r05_object[R05_PRINTEDSCH_OBJ_ID].active = is_game_flag(PRINTED_SCHOOL_SCHEDULE_FLAG);
    r05_object[R05_PRINTEDSCHPHOTO_OBJ_ID].active = is_game_flag(PRINTED_SCHOOL_SCHEDULE_PHOTO_FLAG);
    r05_object[R05_PRINTEDPHOTO_OBJ_ID].active = is_game_flag(PRINTED_PHOTOCOPY_FLAG);
    r05_object[R05_PRINTEDSHEET_OBJ_ID].active = is_game_flag(PRINTED_SHEET_FLAG) && !is_game_flag(GOT_SHEETS_FLAG);
    
    //employeer actor
    if (r05_dialogActor.talking)
        if (!is_game_flag(EMPLOYEE_AT_COMPUTER_FLAG))
            object_play_animation(&r05_object[R05_EMPLOYEER_OBJ_ID], r05d_objAnimIdle, r05_animations, R05_ANIM_TALK);
        else
            object_play_animation(&r05_object[R05_EMPLOYEER_OBJ_ID], r05d_objAnimIdle, r05_animations, R05_ANIM_COMPUTER_TALK);
    else if (is_game_flag(EMPLOYEE_USING_COMPUTER_FLAG))
        object_play_animation(&r05_object[R05_EMPLOYEER_OBJ_ID], r05d_objAnimIdle, r05_animations, R05_ANIM_PRINTING);
    else if (is_game_flag(EMPLOYEE_AT_COMPUTER_FLAG))
        r05_object[R05_EMPLOYEER_OBJ_ID].objId = r05d_objPrinting1;
    else if (is_game_flag(EMPLOYEE_RETURN_FLAG))
    {
        if (object_play_animation(&r05_object[R05_EMPLOYEER_OBJ_ID], r05d_objAnimIdle, r05_animations, R05_ANIM_WALK_REVERSE))
            clear_game_flag(EMPLOYEE_RETURN_FLAG);
    }
    else
        r05_object[R05_EMPLOYEER_OBJ_ID].objId = r05d_objAnimIdle;
}

//update dialog selection
void r05_update_dialog_selection()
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
                        dialog_add(txt(R05_DLG_BONITA_PAPELERIA),1);
                        dialog_add(txt(R05_DLG_PUEDO_LLEVARME_UNA_CARPETA),1);
                        dialog_add(txt(R05_DLG_QUE_SON_ESTAS_FOTOCOPIAS),3);
                        if (!is_game_flag(SCHEDULE_INFO_FLAG))
                            dialog_add(txt(R05_DLG_PARA_QUE_ES_LA),1);
                        else
                            dialog_add(txt(R05_DLG_ME_PUEDES_IMPRIMIR_UN),0);
                        dialog_add(txt(R05_DLG_NO_NECESITO_NADA_GRACIAS),0);
                    break;
                    case 3:
                        dialog_add(txt(R05_DLG_ME_GUSTARIA_LLEVARME_UNA),4);
                    break;
                    case 4:
                        dialog_add(txt(R05_DLG_NO_TENGO_DINERO),1);
                        dialog_add(txt(R05_DLG_NO_ME_INTERESA_GRACIAS), 0);
                    break;
                    
                }
            break;
        }
    }
}

//update room script
void r05_update_room_script()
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
                            script_say_actor(txt(R05_ACT_GRACIAS), &r05_dialogActor);
                        break;
                        case 2:
                            script_say_actor(txt(R05_ACT_ES_UN_NEGOCIO_FAMILIAR), &r05_dialogActor);
                        break;
                        case 3:
                            script_say_actor(txt(R05_ACT_QUEREMOS_QUE_NUESTROS_CLIENT), &r05_dialogActor);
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
                            script_say_actor(txt(R05_ACT_POR_SUPUESTO), &r05_dialogActor);
                        break;
                        case 2:
                            script_say_actor(txt(R05_ACT_TENEMOS_TANTA_CONFIANZA_EN), &r05_dialogActor);
                        break;
                        case 3:
                            script_say_actor(txt(R05_ACT_TAMBIEN_IMPRIMIMOS_LOS_HORAR), &r05_dialogActor);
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
                            script_say_actor(txt(R05_ACT_SON_FOTOCOPIAS_DE_LA), &r05_dialogActor);
                        break;
                        case 2:
                            script_say_actor(txt(R05_ACT_SON_MUY_CODICIADAS_POR), &r05_dialogActor);
                        break;
                        case 3:
                            script_say_actor(txt(R05_ACT_ADEMAS_A_LA_GENTE), &r05_dialogActor);
                        break;
                        default:
                            script_next_dialog_node();
                            end_script();
                        break;
                    }
                break;
                case 4:
                    if (!is_game_flag(SCHEDULE_INFO_FLAG))
                    {
                        switch (roomScript.step)
                        {
                            case 1:
                                script_say_actor(txt(R05_ACT_TENEMOS_UN_CONVENIO_CON), &r05_dialogActor);
                            break;
                            case 2:
                                script_say_actor(txt(R05_ACT_LO_HACEMOS_SIN_COSTE), &r05_dialogActor);
                            break;
                            default:
                                script_next_dialog_node();
                                set_game_flag(SCHEDULE_INFO_FLAG);
                                end_script();
                            break;
                        }
                    }
                    else
                    {
                       switch (roomScript.step)
                       {
                           case 1:
                               script_say_actor(txt(R05_ACT_POR_SUPUESTO), &r05_dialogActor);
                           break;
                           case 2:
                               if (is_game_flag(PHOTOCOPY_ON_PRINTER_FLAG) && !is_game_flag(FULL_CARTRIDGE_NOT_ON_PRINTER_FLAG))
                               {
                                   roomScript.step = 10;
                               }
                               else
                               {
                                   if (object_play_animation(&r05_object[R05_EMPLOYEER_OBJ_ID], r05d_objAnimIdle, r05_animations, R05_ANIM_WALK))
                                       roomScript.step++;
                               }
                           break;
                           case 3:
                               script_say_actor(txt(R05_ACT_TE_LO_IMPRIMO_AHORA), &r05_dialogActor);
                               set_game_flag(EMPLOYEE_AT_COMPUTER_FLAG);
                               set_game_flag(EMPLOYEE_USING_COMPUTER_FLAG);
                           break;
                           case 4:
                                script_wait(20);
                           break;
                           case 5:
                               if (is_game_flag(PRINTED_SCHOOL_SCHEDULE_FLAG) || is_game_flag(PRINTED_SCHOOL_SCHEDULE_PHOTO_FLAG) || is_game_flag(PRINTED_PHOTOCOPY_FLAG))
                                   script_say_actor(txt(R05_ACT_OH_VAYA_CREO_QUE), &r05_dialogActor);
                               else if (is_game_flag(SHEETS_NOT_ON_PRINTER_FLAG) && !is_game_flag(PHOTOCOPY_ON_PRINTER_FLAG))
                                   script_say_actor(txt(R05_ACT_UMMM_LO_SIENTO_ME), &r05_dialogActor);
                               else if (is_game_flag(FULL_CARTRIDGE_NOT_ON_PRINTER_FLAG) && !is_game_flag(EMPTY_CARTRIDGE_ON_PRINTER_FLAG))
                                   script_say_actor(txt(R05_ACT_UMMM_LO_SIENTO_LA), &r05_dialogActor);
                               else
                               {
                                   roomScript.step = 20;
                                   play_sound(sd_printer);
                               }
                           break;
                           case 20:
                               clear_game_flag(EMPLOYEE_USING_COMPUTER_FLAG);
                               r05_object[R05_PRINTER_OBJ_ID].active = true;

                               
                               if (is_game_flag(PHOTOCOPY_ON_PRINTER_FLAG))
                               {
                                   set_game_flag(USED_PHOTOCOPY_FLAG);
                                   if (object_play_animation(&r05_object[R05_PRINTER_OBJ_ID], r05d_objPrintPhoto1, r05_animations, R05_ANIM_PRINT_PHOTO))
                                   {
                                       roomScript.step++;
                                       set_game_flag(PRINTED_PHOTOCOPY_FLAG);
                                       clear_game_flag(PHOTOCOPY_ON_PRINTER_FLAG);
                                       //r05_object[R05_PRINTEDPHOTO_OBJ_ID].active = true;
                                   }
                               }
                               else
                               {
                                   set_game_flag(USED_SHEETS_FLAG);
                                   set_game_flag(SHEETS_NOT_ON_PRINTER_FLAG);
                                   
                                   if (is_game_flag(EMPTY_CARTRIDGE_ON_PRINTER_FLAG))
                                   {
                                       if (object_play_animation(&r05_object[R05_PRINTER_OBJ_ID], r05d_objPrintSchdEmpty1, r05_animations, R05_ANIM_PRINT_SCHD_EMPTY))
                                       {
                                           roomScript.step++;
                                           set_game_flag(PRINTED_SHEET_FLAG);
                                           clear_game_flag(USED_SHEETS_FLAG);
                                       }
                                   }
                                   else
                                   {
                                       if (object_play_animation(&r05_object[R05_PRINTER_OBJ_ID], r05d_objPrintSchd1, r05_animations, R05_ANIM_PRINT_SCHD))
                                       {
                                           roomScript.step++;
                                           set_game_flag(PRINTED_SCHOOL_SCHEDULE_FLAG);
                                           //r05_object[R05_PRINTEDSCH_OBJ_ID].active = true;
                                       }
                                   }
                               }
                           break;
                           case 21:
                               script_say_actor(txt(R05_ACT_YA_LO_TIENES), &r05_dialogActor);
                               r05_object[R05_PRINTER_OBJ_ID].active = false;
                               r05_animations[r05_object[R05_PRINTER_OBJ_ID].animationId - 1].frame = 0;
                           break;
                           case 10:
                               script_say(txt(R05_SAY_ESPERA_MEJOR_NO_GRACIAS));
                           break;
                           case 11:
                               change_player_dir(DIR_FRONT);
                               script_say(txt(R05_SAY_SI_IMPRIMO_EL_HORARIO));
                           break;
                           default:
                               change_player_dir(DIR_RIGHT);
                               r05_object[R05_PRINTER_OBJ_ID].active = false;
                               clear_game_flag(EMPLOYEE_USING_COMPUTER_FLAG);
                               if (is_game_flag(EMPLOYEE_AT_COMPUTER_FLAG))
                               {
                                  set_game_flag(EMPLOYEE_RETURN_FLAG);
                                  clear_game_flag(EMPLOYEE_AT_COMPUTER_FLAG);
                               }
                               script_next_dialog_node();
                               end_script();
                           break;
                       }
                    }
                break;
                case 201:
                    switch (roomScript.step)
                    {
                        case 1:
                            script_say_actor(txt(R05_ACT_CADA_FOTOCOPIA_VALE_25), &r05_dialogActor);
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
                            script_say_actor(txt(R05_ACT_LO_SIENTO_NO_TE), &r05_dialogActor);
                        break;
                        case 2:
                            script_say_actor(txt(R05_ACT_ES_UN_ARTICULO_MUY), &r05_dialogActor);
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
            case r05_door:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R05_SAY_PUERTA));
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
                                if ((is_game_flag(GOT_PHOTOCOPY_STOLEN_FLAG) || is_game_flag(GOT_PHOTOCOPY_FLAG)) && !is_game_flag(EMPLOYEER_STOLEN_ADVICE_FLAG))
                                    script_say_actor(txt(R05_ACT_OYE_QUE_LLEVAS_AHI), &r05_dialogActor);
                                else
                                {
                                    change_room_pos(STREET_ROOM_NUM, 258, 138);
                                    end_script();
                                }
                            break;
                            case 2:
                                change_player_dir(DIR_RIGHT);
                                if (is_game_flag(GOT_PHOTOCOPY_STOLEN_FLAG))
                                    script_say_actor(txt(R05_ACT_DISCULPA_PERO_NO_PUEDES), &r05_dialogActor);
                                else
                                    script_say(txt(R05_SAY_NADA_LLEVO_LA_HOJA));
                            break;
                            case 3:
                                if (is_game_flag(GOT_PHOTOCOPY_STOLEN_FLAG))
                                {
                                    script_say_actor(txt(R05_ACT_SI_NO_TIENES_DINERO), &r05_dialogActor);
                                    end_script();
                                }
                                else
                                    script_say_actor(txt(R05_ACT_AH_SI_PERDONA_NO), &r05_dialogActor);
                                break;
                            case 4:
                                set_game_flag(EMPLOYEER_STOLEN_ADVICE_FLAG);
                                change_room_pos(STREET_ROOM_NUM, 258, 138);
                                end_script();
                            break;
                            default:
                                end_script();
                                break;
                        }
                    break;                    
                }
                break;            
            case r05_folders:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R05_SAY_UNAS_BONITAS_CARPETAS_PARA));
                                break;
                            case 1:
                                script_say(txt(R05_SAY_Y_DE_MUY_ALTA));
                                break;
                            case 2:
                                script_say_actor(txt(R05_ACT_PUEDES_LLEVARTE_UNA_GRATIS), &r05_dialogActor);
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
                                    if (is_game_flag(GOT_FOLDER_FLAG))
                                    {
                                        script_say(txt(R05_SAY_EL_DEPENDIENTE_HA_DICHO));
                                        end_script();
                                    }
                                    else
                                        script_move_player_to_target();
                                    break;
                                case 1:
                                    script_take_object(NULL, GOT_FOLDER_FLAG, id_folder);
                                    break;
                                case 2:
                                    script_say_actor(txt(R05_ACT_TENEMOS_TANTA_CONFIANZA_EN_2), &r05_dialogActor);
                                    break;
                                default:
                                    end_script();
                                    break;
                            }
                    break;
                }
                break;            
            case r05_stationeryMaterial:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R05_SAY_SIEMPRE_ME_HAN_ENCANTADO));
                                break;
                            case 1:
                                script_say(txt(R05_SAY_PERO_NO_ME_INTERESA));
                                break;
                            case 2:
                                script_say_actor(txt(R05_ACT_TODO_NUESTRO_MATERIAL_ES), &r05_dialogActor);
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;                    
                }
                break;            
            case r05_photocopies:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R05_SAY_SON_UNAS_FOTOCOPIAS_CON));
                                break;
                            case 1:
                                script_say_actor(txt(R05_ACT_TODO_CHAVAL_DEL_INSTITUTO), &r05_dialogActor);
                                break;
                            case 2:
                                script_say_actor(txt(R05_ACT_POR_25_PESETAS_PUEDES), &r05_dialogActor);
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
                                    script_take_object(&r05_object[R05_PHOTOCOPY_OBJ_ID].active, GOT_PHOTOCOPY_STOLEN_FLAG, id_photocopy);
                                default:
                                    end_script();
                                    break;
                            }
                    break;
                }
                break;            
            case r05_paper:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                if (is_game_flag(PHOTOCOPY_ON_PRINTER_FLAG))
                                {
                                    script_say(txt(R05_SAY_HE_SUSTITUIDO_LAS_HOJAS));
                                    end_script();
                                }
                                else
                                    script_say(txt(R05_SAY_ES_EL_PAPEL_QUE));
                                break;
                            default:
                                script_say(txt(R05_SAY_UN_A4_ESTANDAR));
                                end_script();
                                break;
                        }
                    break;
                    case TAKE:
                            switch (roomScript.step)
                            {
                                case 0:
                                    begin_script();
                                    script_move_player(R05_PRINTER_X, R05_PRINTER_Y);
                                    break;
                                case 1:
                                    change_player_dir(DIR_RIGHT);
                                    if (is_game_flag(PHOTOCOPY_ON_PRINTER_FLAG))
                                    {
                                        script_take_object(&r05_object[R05_SHEETSPHOTO_OBJ_ID].active, GOT_PHOTOCOPY_STOLEN_FLAG, id_photocopy);
                                        clear_game_flag(PHOTOCOPY_ON_PRINTER_FLAG);
                                    }
                                    else
                                    {
                                        script_take_object(&r05_object[R05_SHEETS_OBJ_ID].active, GOT_SHEETS_FLAG, id_sheet);
                                        set_game_flag(SHEETS_NOT_ON_PRINTER_FLAG);
                                    }
                                    break;
                                default:
                                    end_script();
                                    break;
                            }
                    break;
                }
                break;            
            case r05_cartridge:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R05_SAY_ES_EL_CARTUCHO_DE));
                                break;
                            default:
                                if (!is_game_flag(FULL_CARTRIDGE_NOT_ON_PRINTER_FLAG))
                                    script_say(txt(R05_SAY_PARECE_LLENO));
                                else if (is_game_flag(EMPTY_CARTRIDGE_ON_PRINTER_FLAG))
                                    script_say(txt(R05_SAY_PARECE_VACIO));
                                end_script();
                                break;
                        }
                    break;
                    case TAKE:
                            switch (roomScript.step)
                            {
                                case 0:
                                    begin_script();
                                    script_move_player(R05_PRINTER_X, R05_PRINTER_Y);
                                    break;
                                case 1:
                                    change_player_dir(DIR_RIGHT);
                                    if (!is_game_flag(FULL_CARTRIDGE_NOT_ON_PRINTER_FLAG))
                                    {
                                        set_game_flag(FULL_CARTRIDGE_NOT_ON_PRINTER_FLAG);
                                        script_take_object(&r05_object[R05_CARTRIDGEFULL_OBJ_ID].active, GOT_FULL_CARTRIDGE_FLAG, id_fullCartridge);
                                    }
                                    else if (is_game_flag(EMPTY_CARTRIDGE_ON_PRINTER_FLAG))
                                    {
                                        clear_game_flag(EMPTY_CARTRIDGE_ON_PRINTER_FLAG);
                                        if (!is_game_flag(OPENED_EMPTY_CARTRIDGE_FLAG))
                                            script_take_object(&r05_object[R05_CARTRIDGEEMPTY_OBJ_ID].active, GOT_EMPTY_CARTRIDGE_FLAG, id_emptyCartridge);
                                        else
                                            script_take_object(&r05_object[R05_CARTRIDGEEMPTY_OBJ_ID].active, GOT_EMPTY_CARTRIDGE_FLAG, id_openedEmptyCartridge);
                                    }
                                    break;
                                default:
                                    end_script();
                                    break;
                            }
                    break;
                }
                break;            
            case r05_printer:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R05_SAY_ES_LA_IMPRESORA_DE));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                    case USE_WITH:
                        switch (roomScript.invObject)
                        {
                            case id_sheet:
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
                                        clear_game_flag(SHEETS_NOT_ON_PRINTER_FLAG);
                                        clear_game_flag(GOT_SHEETS_FLAG);
                                        script_remove_inv_object(id_sheet);
                                    break;
                                    default:
                                        end_script();
                                    break;
                                }
                            break;
                            case id_photocopy:
                                switch (roomScript.step)
                                {
                                    case 0:
                                        begin_script();
                                        if (is_game_flag(GOT_PHOTOCOPY_STOLEN_FLAG))
                                            script_move_player_to_target();
                                        else
                                        {
                                            script_say(txt(R05_SAY_MEJOR_ME_LA_GUARDO));
                                            end_script();
                                        }
                                    break;
                                    case 1:
                                        script_player_take_state();
                                    break;
                                    case 2:
                                        r05_object[R05_SHEETSPHOTO_OBJ_ID].active = true;
                                        set_game_flag(PHOTOCOPY_ON_PRINTER_FLAG);
                                        clear_game_flag(GOT_PHOTOCOPY_STOLEN_FLAG);
                                        script_remove_inv_object(id_photocopy);
                                    break;
                                    default:
                                        end_script();
                                    break;
                                }
                            break;
                            case id_emptyCartridge:
                            case id_openedEmptyCartridge:
                                switch (roomScript.step)
                                {
                                    case 0:
                                        begin_script();
                                        if (!is_game_flag(FULL_CARTRIDGE_NOT_ON_PRINTER_FLAG))
                                        {
                                            script_say(txt(R05_SAY_YA_HAY_UN_CARTUCHO));
                                            end_script();
                                        }
                                        else
                                            script_move_player(R05_PRINTER_X, R05_PRINTER_Y);
                                    break;
                                    case 1:
                                        script_player_take_state();
                                    break;
                                    case 2:
                                        r05_object[R05_CARTRIDGEEMPTY_OBJ_ID].active = true;
                                        set_game_flag(EMPTY_CARTRIDGE_ON_PRINTER_FLAG);
                                        clear_game_flag(GOT_EMPTY_CARTRIDGE_FLAG);
                                        script_remove_inv_object(roomScript.invObject);
                                    break;
                                    default:
                                        end_script();
                                    break;
                                }
                            break;
                            case id_fullCartridge:
                                switch (roomScript.step)
                                {
                                    case 0:
                                        begin_script();
                                        if (is_game_flag(EMPTY_CARTRIDGE_ON_PRINTER_FLAG))
                                        {
                                            script_say(txt(R05_SAY_YA_HAY_UN_CARTUCHO));
                                            end_script();
                                        }
                                        else
                                            script_move_player(R05_PRINTER_X, R05_PRINTER_Y);
                                    break;
                                    case 1:
                                        script_player_take_state();
                                    break;
                                    case 2:
                                        r05_object[R05_CARTRIDGEFULL_OBJ_ID].active = true;
                                        clear_game_flag(FULL_CARTRIDGE_NOT_ON_PRINTER_FLAG);
                                        clear_game_flag(GOT_FULL_CARTRIDGE_FLAG);
                                        script_remove_inv_object(id_fullCartridge);
                                    break;
                                    default:
                                        end_script();
                                    break;
                                }
                            break;
                        }
                    break;
                }
                break;            
            case r05_printedPaper:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                if (is_game_flag(PRINTED_SCHOOL_SCHEDULE_FLAG))
                                    script_say(txt(R05_SAY_LA_IMPRESORA_HA_IMPRESO));
                                else if (is_game_flag(PRINTED_SCHOOL_SCHEDULE_PHOTO_FLAG))
                                    script_say(txt(R05_SAY_LA_IMPRESORA_HA_IMPRESO_2));
                                else if (is_game_flag(PRINTED_PHOTOCOPY_FLAG))
                                    script_say(txt(R05_SAY_COMO_EL_CARTUCHO_NO));
                                else if (is_game_flag(PRINTED_SHEET_FLAG))
                                    script_say(txt(R05_SAY_COMO_EL_CARTUCHO_NO_2));
                                else
                                    end_script();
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
                                    script_move_player(R05_PRINTER_X, R05_PRINTER_Y);
                                    break;
                                case 1:
                                    change_player_dir(DIR_RIGHT);
                                    if (is_game_flag(PRINTED_SCHOOL_SCHEDULE_FLAG))
                                    {
                                        clear_game_flag(PRINTED_SCHOOL_SCHEDULE_FLAG);
                                        script_take_object(&r05_object[R05_PRINTEDSCH_OBJ_ID].active, GOT_PRINTED_SCH_FLAG, id_schedule);
                                    }
                                    else if (is_game_flag(PRINTED_SCHOOL_SCHEDULE_PHOTO_FLAG))
                                    {
                                        clear_game_flag(PRINTED_SCHOOL_SCHEDULE_PHOTO_FLAG);
                                        script_take_object(&r05_object[R05_PRINTEDSCHPHOTO_OBJ_ID].active, GOT_PRINTED_SCH_PHOTO_FLAG, id_photocopySchedule);
                                    }
                                    else if (is_game_flag(PRINTED_PHOTOCOPY_FLAG))
                                    {
                                        clear_game_flag(PRINTED_PHOTOCOPY_FLAG);
                                        script_take_object(&r05_object[R05_PRINTEDPHOTO_OBJ_ID].active, GOT_PHOTOCOPY_FLAG, id_photocopy);
                                    }
                                    else if (is_game_flag(PRINTED_SHEET_FLAG))
                                    {
                                        clear_game_flag(PRINTED_SHEET_FLAG);
                                        script_take_object(&r05_object[R05_PRINTEDSHEET_OBJ_ID].active, GOT_SHEETS_FLAG, id_sheet);
                                    }
                                    break;
                                default:
                                    end_script();
                                    break;
                            }
                    break;
                }
                break;            
            case r05_mouse:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R05_SAY_ES_EL_RATON_DEL));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;                    
                }
                break;            
            case r05_monitor:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R05_SAY_ES_EL_MONITOR_DEL));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;                    
                }
                break;
            case r05_employee:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R05_SAY_ES_EL_SERVICIAL_DEPENDIENTE));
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
                                script_move_player(137, 88);
                            break;
                            case 1:
                                change_player_dir(DIR_RIGHT);
                                script_say_actor(txt(R05_ACT_HOLA_EN_QUE_TE), &r05_dialogActor);
                            break;
                            case 2:
                                script_start_dialog(1);
                                end_script();
                            break;
                        }
                    break;
                    case GIVE:
                        switch (roomScript.invObject)
                        {
                            case id_photocopy:
                                switch (roomScript.step)
                                {
                                    case 0:
                                        begin_script();
                                        script_say_actor(txt(R05_ACT_GRAAAACIAS), &r05_dialogActor);
                                    break;
                                    case 1:
                                        clear_game_flag(GOT_PHOTOCOPY_STOLEN_FLAG);
                                        r05_object[R05_PHOTOCOPY_OBJ_ID].active = true;
                                        script_remove_inv_object(id_photocopy);
                                    break;
                                    default:
                                        end_script();
                                    break;
                                }
                            break;
                            case id_coin:
                                begin_script();
                                script_say(txt(R05_SAY_DEBERIA_GUARDARME_TODO_EL));
                                end_script();
                            break;
                            default:
                                begin_script();
                                switch (rand() % 4)
                                {
                                    case 0:
                                        script_say_actor(txt(R05_ACT_OH_GRACIAS_PERO_NO), &r05_dialogActor);
                                    break;
                                    case 1:
                                        script_say_actor(txt(R05_ACT_MUY_AMABLE_PERO_NO), &r05_dialogActor);
                                    break;
                                    case 2:
                                        script_say_actor(txt(R05_ACT_NO_GRACIAS_NO_UTILIZAMOS), &r05_dialogActor);
                                    break;
                                    case 3:
                                        script_say_actor(txt(R05_ACT_UMMM_NO_ESTOY_INTERESADO), &r05_dialogActor);
                                    break;
                                    case 4:
                                        script_say_actor(txt(R05_ACT_TE_PUEDE_HACER_MAS), &r05_dialogActor);
                                    break;
                                }
                                end_script();
                            break;
                        }
                    break;
                }
                break;
            case R05_WELLCOME_SCRIPT:
                switch (roomScript.step)
                {
                    case 0:
                        begin_script();
                        if (!is_game_flag(WELLCOME_FLAG))
                            script_say_actor(txt(R05_ACT_HOLA_BIENVENIDO_A_NUESTRA), &r05_dialogActor);
                        else
                        {
                            script_say_actor(txt(R05_ACT_HOLA_BIENVENIDO_DE_NUEVO), &r05_dialogActor);
                            end_script();
                        }
                        break;
                    case 1:
                        script_say_actor(txt(R05_ACT_MIRA_TODO_LO_QUE), &r05_dialogActor);
                        break;
                    case 2:
                        script_say_actor(txt(R05_ACT_ESTAMOS_AQUI_PARA_AYUDAR), &r05_dialogActor);
                        set_game_flag(WELLCOME_FLAG);
                        break;
                    default:
                        end_script();
                        break;
                }
                break;
        }
    }
}
