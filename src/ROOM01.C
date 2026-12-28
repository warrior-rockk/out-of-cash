/*
=========================================================
 Room Number:   01
 Room Name:     01_bedRoom
=========================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "engine.h"
#include "room01.h"
#include "lang.h"

//Funtion to return the name of hotspot by color code
void r01_get_hotspot_name(uint8_t colorCode, char *s)
{
    //check the object
    switch(colorCode)
    {
        case r01_guitar:
                strcpy(s, txt(R01_STR_GUITARRA));
            break;
        case r01_stereo:
                strcpy(s, txt(R01_STR_MINICADENA));
            break;
        case r01_door:
                strcpy(s, txt(R01_STR_PUERTA));
            break;
        case r01_cassette:
            if (!is_game_flag(GOT_CASSETTE_FLAG))
                strcpy(s, txt(R01_STR_CASETE));
            else
                strcpy(s, "");    
            break;
        case r01_spider:
                strcpy(s, txt(R01_STR_ARANA));
            break;
        case r01_drums:
                strcpy(s, txt(R01_STR_TAMBOR));
            break;
        case r01_thing:
            if (!is_game_flag(GOT_COIN_FLAG))
                strcpy(s, txt(R01_STR_COSA));
            else
                strcpy(s, "");
            break;
        case r01_glasses:
                strcpy(s, txt(R01_STR_GAFAS));
            break;
        case r01_cd:
                strcpy(s, txt(R01_STR_CD));
            break;
        case r01_poster:
                strcpy(s, txt(R01_STR_POSTER));
            break;
        case r01_draws:
                strcpy(s, txt(R01_STR_CAJONES));
            break;
        case r01_sofa:
                strcpy(s, txt(R01_STR_SOFA));
            break;
        case r01_computer:
                strcpy(s, txt(R01_STR_ORDENADOR));
            break;
        case r01_toys:
                strcpy(s, txt(R01_STR_FIGURAS));
            break;
        case r01_cartridge:
            if (r01_object[R01_CARTRIDGE_OBJ_ID].active)
            {
                strcpy(s, txt(R01_STR_CARTUCHO_VACIO));
                break;
            }
        case r01_printer:
                strcpy(s, txt(R01_STR_IMPRESORA));
            break;
        case r01_book1:
                strcpy(s, txt(R01_STR_LIBRO_1));
            break;
        case r01_book2:
            if (!is_game_flag(GOT_BOOK_FLAG))
                strcpy(s, txt(R01_STR_LIBRO_3));
            else
                strcpy(s, "");
            break;
        case r01_book3:
                strcpy(s, txt(R01_STR_REVISTA));
            break;
        case r01_book4:
                strcpy(s, txt(R01_STR_LIBRO_2));
            break;
        case r01_window:
                strcpy(s, txt(R01_STR_VENTANA));
            break;
        default:
            strcpy(s, "");
    }
}

//function to return default hotspot verb
enum verbs r01_get_default_hotspot_verb(uint8_t colorCode)
{
    //check the object
    switch(colorCode)
    {
        case r01_guitar:
            return LOOK;
            break;
        case r01_stereo:
            return LOOK;
            break;
        case r01_door:
            return OPEN;
            break;
        case r01_cassette:
            return LOOK;
            break;
        case r01_spider:
            return LOOK;
            break;
        case r01_drums:
            return LOOK;
            break;
        case r01_thing:
            return LOOK;
            break;
        case r01_glasses:
            return LOOK;
            break;
        case r01_cd:
            return LOOK;
            break;
        case r01_poster:
            return LOOK;
            break;
        case r01_draws:
            return OPEN;
            break;
        case r01_sofa:
            return LOOK;
            break;
        case r01_computer:
            return USE;
            break;
        case r01_toys:
            return LOOK;
            break;
        case r01_cartridge:
            if (r01_object[R01_CARTRIDGE_OBJ_ID].active)
            {
                return LOOK;
                break;
            }
        case r01_printer:
            return LOOK;
            break;
        case r01_book1:
            return LOOK;
            break;
        case r01_book2:
            return LOOK;
            break;
        case r01_book3:
            return LOOK;
            break;
        case r01_book4:
            return LOOK;
            break;
        default:
            return LOOK;
    }
}

//function to return room object info
tObject* r01_get_object_info(uint8_t numObject)
{
    if (numObject < R01_ROOM_NUM_OBJS)
        return &r01_object[numObject];
    else
        return NULL;
}

//function to init room
void r01_room_init()
{
    //rewind computer animation
    r01_animations[r01_object[R01_COMPUTER_OBJ_ID].animationId].frameTime = 0;
    r01_animations[r01_object[R01_COMPUTER_OBJ_ID].animationId].frame = r01d_objCompBoot1;
    
    if (!is_game_flag(GAME_START_FLAG))
        start_script(R01_GAME_START_SCRIPT);
        
    game_fade_in();
}

//global funcion to update room
void r01_room_update()
{
    //update room objects
    r01_update_room_objects();

    //update dialog line selection
    r01_update_dialog_selection();
    
    //update room script
    r01_update_room_script();
}

//update room objects
void r01_update_room_objects()
{
    //Stereo
    r01_object[R01_STEREO01_OBJ_ID].active  = is_game_flag(STEREO_ON_FLAG);
    object_play_animation(&r01_object[R01_STEREO01_OBJ_ID], r01d_objStereo01, r01_animations, R01_ANIM_PLAY_STEREO);

    r01_object[R01_COMPUTER_OBJ_ID].active  = is_game_flag(USED_COMPUTER_FLAG);
    r01_object[R01_COIN_OBJ_ID].active      = !is_game_flag(GOT_COIN_FLAG);
    r01_object[R01_CASSETTE_OBJ_ID].active  = !is_game_flag(GOT_CASSETTE_FLAG);
    r01_object[R01_BOOK_OBJ_ID].active      = !is_game_flag(GOT_BOOK_FLAG);
    //r01_object[R01_GUITAR_OBJ_ID].active  = !is_game_flag(GOT_GUITAR_FLAG);

    r01_object[R01_OPENPRINTER_OBJ_ID].active   = is_game_flag(OPEN_PRINTER_FLAG);
    r01_object[R01_CARTRIDGE_OBJ_ID].active     = is_game_flag(OPEN_PRINTER_FLAG) && !is_game_flag(GOT_EMPTY_CARTRIDGE_FLAG);
}

//update dialog selection
void r01_update_dialog_selection()
{

}

//update room script
void r01_update_room_script()
{
//if script active is room script type
    if (roomScript.active && roomScript.type == ROOM_SCRIPT_TYPE)
    {
        //sequence actions
        switch (roomScript.object)
        {
            case r01_guitar:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R01_SAY_MI_GUITARRA_MARCA_SONORA));
                                break;
                            case 1:
                                script_say(txt(R01_SAY_MI_INTENTO_FRUSTADO_DE));
                                break;
                            default:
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
                                script_say(txt(R01_SAY_ES_MEJOR_QUE_SE));
                                break;
                            case 1:
                                script_say(txt(R01_SAY_POR_MI_BIEN_Y));
                                end_script();
                                break;
                        }
                    break;
                }
                break;            
            case r01_stereo:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                if (!is_game_flag(STEREO_ON_FLAG))
                                    script_say(txt(R01_SAY_ES_MI_MINICADENA_HIFI));
                                else
                                {
                                    script_say(txt(R01_SAY_LA_MINICADENA_ESTA_EN));
                                    end_script();
                                }
                                break;
                            case 1:
                                script_say(txt(R01_SAY_CON_DOBLE_PLETINA_SINTONIZAD));
                                break;
                            case 2:
                                if (!is_game_flag(USED_CASSETTE_FLAG))
                                    script_say(txt(R01_SAY_ALUCINA));
                                else
                                    script_say(txt(R01_SAY_AHORA_TIENE_UNA_CINTA));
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
                                if (!is_game_flag(USED_CASSETTE_FLAG))
                                {
                                    script_say(txt(R01_SAY_NO_HAY_NINGUN_CASETE));
                                    end_script();
                                }
                                else if (is_game_flag(CASSETTE_BROKEN_FLAG))
                                {
                                    script_say(txt(R01_SAY_LA_CINTA_SE_HA));
                                    end_script();
                                }
                                else
                                    script_move_player_to_target();
                                break;
                            case 1:
                                script_play_sound(sd_cassettePlay);
                            break;
                            case 2:
                                script_player_take_state();
                                break;
                            case 3:
                                toggle_game_flag(STEREO_ON_FLAG);
                                r01_object[R01_STEREO01_OBJ_ID].active = is_game_flag(STEREO_ON_FLAG);
                                roomScript.step++;
                            break;
                            case 4:
                                script_play_sound(sd_cassetteSong);
                            break;
                            case 5:
                                script_wait(36);
                            break;
                            case 6:
                                play_player_animation(ANIM_PLY_SURPRISE);
                                script_wait(20);
                            break;
                            case 7:
                                clear_game_flag(STEREO_ON_FLAG);
                                set_game_flag(CASSETTE_BROKEN_FLAG);
                                script_say(txt(R01_SAY_YA_SE_HA_ENGANCHADO));
                            break;
                            default:
                                end_script();
                                break;
                        }
                        break;
                    case USE_WITH:
                        switch (roomScript.invObject)
                        {
                            case id_cassette:
                                switch (roomScript.step)
                                {
                                    case 0:
                                        begin_script();
                                        script_move_player_to_target();
                                        break;
                                    case 1:
                                        script_play_sound(sd_cassettePut);
                                    break;
                                    case 2:
                                        script_player_take_state();
                                        break;
                                    case 3:
                                        script_remove_inv_object(id_cassette);
                                        set_game_flag(USED_CASSETTE_FLAG);
                                        end_script();
                                        break;
                                }
                                break;
                        }
                        break;
                }
                break;            
            case r01_door:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R01_SAY_ES_LA_PUERTA_QUE));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                    case OPEN ... CLOSE:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R01_SAY_SIEMPRE_ESTA_ABIERTA));
                                break;
                            case 1:
                                begin_script();
                                script_say(txt(R01_SAY_NO_TENGO_SECRETOS_PARA));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                    case GO:
                    case USE:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_move_player(roomScript.hsX,154);
                            break;
                            case 1:
                                script_move_player_no_clip(roomScript.hsX, 240);
                            break;
                            case 2:
                                change_room_pos(CORRIDOR_ROOM_NUM,174,38);
                                end_script();
                                break;
                        }
                        break;
                }
                break;            
            case r01_cassette:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R01_SAY_ES_UN_CASETE_DE));
                                break;
                            case 1:
                                begin_script();
                                script_say(txt(R01_SAY_LA_ULTIMA_COMPRA_QUE));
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
                                script_take_object(&r01_object[R01_CASSETTE_OBJ_ID].active, GOT_CASSETTE_FLAG, id_cassette);
                                end_script();
                                break;
                        }
                        break;
                }
                break;            
            case r01_spider:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R01_SAY_ES_MI_FIGURA_EXCLUSIVA));
                                break;
                            case 1:
                                begin_script();
                                script_say(txt(R01_SAY_POR_EL_PODER_DE));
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
                                script_say(txt(R01_SAY_NO_CREO_QUE_UNA));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                }
                break;            
            case r01_drums:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R01_SAY_ES_MI_TAMBOR_DE));
                                break;
                            case 1:
                                begin_script();
                                script_say(txt(R01_SAY_EN_LA_EPOCA_QUE));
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
                                script_say(txt(R01_SAY_YA_DEJE_EL_TAMBOR));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                }
                break;            
            case r01_thing:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R01_SAY_NO_SE_QUE_PUEDE));
                                break;
                            case 1:
                                begin_script();
                                script_say(txt(R01_SAY_BRILLA_UN_POCO_Y));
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
                                script_say(txt(R01_SAY_NO_CONSIGO_COGERLO));
                                break;
                            case 1:
                                begin_script();
                                script_say(txt(R01_SAY_ESTA_MUY_PEGADO_AL));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                    case USE_WITH:
                        switch (roomScript.invObject)
                        {
                            case id_spatula:
                                switch (roomScript.step)
                                {
                                    case 0:
                                        begin_script();
                                        script_move_player_to_target();
                                        break;
                                    case 1:
                                        script_play_sound(sd_unglue);
                                    break;
                                    case 2:
                                        set_game_flag(GOT_COIN_FLAG);
                                        r01_object[R01_COIN_OBJ_ID].active = false;
                                        script_add_inv_object(id_coin);
                                        break;
                                    case 3:
                                        script_say(txt(R01_SAY_EUREKA_CON_LA_ESPATULA));
                                        break;
                                    case 4:
                                        script_say(txt(R01_SAY_ES_UNA_MONEDA_DE));
                                        end_script();
                                        break;
                                }
                                break;
                            case id_knife:
                                switch (roomScript.step)
                                {
                                    case 0:
                                        begin_script();
                                        script_say(txt(R01_SAY_TIENE_MUY_POCA_SUPERFICIE));
                                    break;
                                    case 1:
                                        script_say(txt(R01_SAY_NECESITO_ALGO_MAS_ANCHO));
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
            case r01_glasses:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R01_SAY_SON_MIS_GAFAS_DE));
                                break;
                            case 1:
                                begin_script();
                                script_say(txt(R01_SAY_TAMBIEN_LAS_USO_CUANDO));
                                break;
                            default:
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
                                script_say(txt(R01_SAY_NO_CREO_QUE_LAS));
                                break;
                            case 1:
                                begin_script();
                                script_say(txt(R01_SAY_CON_ESTA_RESOLUCION_VGA));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                }
                break;            
            case r01_cd:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R01_SAY_UN_AMIGO_TRAJO_AL));
                                break;
                            case 1:
                                script_say(txt(R01_SAY_SE_SUPONE_QUE_VA));
                                break;
                            case 2:
                                script_say(txt(R01_SAY_COMO_DE_MOMENTO_NO));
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
                                script_say(txt(R01_SAY_AHI_ESTA_BIEN));
                                break;
                            case 1:
                                script_say(txt(R01_SAY_SU_BRILLO_AHUYENTA_A));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                }
                break;            
            case r01_poster:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R01_SAY_MI_OTRO_GRUPO_FAVORITO));
                            break;
                            case 1:
                                script_say(txt(R01_SAY_TENGO_EL_PRESENTIMIENTO_QUE));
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
                                script_say(txt(R01_SAY_ESTA_MEJOR_ENGANCHADO_A));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                }
                break;            
            case r01_draws:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R01_SAY_ESTOS_CAJONES_NO_GUARDAN));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                    case USE:
                    case OPEN:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R01_SAY_NO_HAY_NADA_DE));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                }
                break;            
            case r01_sofa:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R01_SAY_CUANTOS_CHAVALES_PUEDEN_PERM));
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
                                script_say(txt(R01_SAY_NO_TENGO_TIEMPO_PARA));
                                break;
                            case 1:
                                script_say(txt(R01_SAY_HE_DE_AVERIGUAR_COMO));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                }
                break;            
            case r01_computer:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R01_SAY_MI_FLAMANTE_PENTIUM_A));
                                break;
                            case 1:
                                script_say(txt(R01_SAY_LE_HE_INSTALADO_HACE));
                                break;
                            case 2:
                                script_say(txt(R01_SAY_PERO_SIGO_PREFIRIENDO_MI));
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
                                script_move_player(235, 142);
                            break;
                            case 1:
                                player_take_state();
                                set_game_flag(USED_COMPUTER_FLAG);
                                script_play_sound(sd_computerBoot);
                            break;
                            case 2:
                                script_object_play_animation(&r01_object[R01_COMPUTER_OBJ_ID], r01d_objCompBoot1, r01_animations, R01_ANIM_ON_COMPUTER);
                            break;
                            case 3:
                                object_play_animation(&r01_object[R01_COMPUTER_OBJ_ID], r01d_objCompBoot6, r01_animations, R01_ANIM_BIOS_COMPUTER);
                                script_play_sound_wait(sd_computerBoot);
                            break;
                            case 4:
                                play_player_animation(ANIM_PLY_HAPPY_IDLE);
                                script_play_sound_wait(sd_win95Startup);
                                object_play_animation(&r01_object[R01_COMPUTER_OBJ_ID], r01d_objCompBoot6, r01_animations, R01_ANIM_W95_COMPUTER);
                            break;
                            case 5:
                                play_player_animation(ANIM_PLY_SURPRISE);
                                script_play_sound_wait(sd_w95Error);
                                object_play_animation(&r01_object[R01_COMPUTER_OBJ_ID], r01d_objCompBoot6, r01_animations, R01_ANIM_ERROR_COMPUTER);
                            break;
                            case 6:
                                script_say(txt(R01_SAY_ODIO_WINDOWS));
                            break;
                            case 7:
                                script_player_take_state();
                            break;
                            default:
                                clear_game_flag(USED_COMPUTER_FLAG);
                                end_script();
                            break;
                        }
                    break;
                }
                break;            
            case r01_toys:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R01_SAY_SON_MIS_FIGURAS_DE));
                                break;
                            case 1:
                                begin_script();
                                script_say(txt(R01_SAY_MIRA_COMO_BRILLAN_ESOS));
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
                                script_say(txt(R01_SAY_PREFIERO_DEJARLOS_AQUI));
                                break;
                            case 1:
                                begin_script();
                                script_say(txt(R01_SAY_VAN_A_SER_MI));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                }
                break;            
            case r01_cartridge:
                if (r01_object[R01_CARTRIDGE_OBJ_ID].active)
                {
                    switch(roomScript.verb)
                    {
                        case LOOK:
                            switch (roomScript.step)
                            {
                                case 0:
                                    begin_script();
                                    script_say(txt(R01_SAY_ES_EL_CARTUCHO_DE));
                                break;
                                case 1:
                                    script_say(txt(R01_SAY_PERO_ESTA_VACIO));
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
                                    script_take_object(NULL, GOT_EMPTY_CARTRIDGE_FLAG, id_emptyCartridge);
                                    break;
                                case 2:
                                    script_wait(5);
                                    break;
                                default:
                                    end_script();
                                    break;
                            }
                        break;
                    }
                break;
                }
                else
                    roomScript.object = r01_printer;
            case r01_printer:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R01_SAY_MI_IMPRESORA_DE_INYECCION));
                                break;
                            case 1:
                                if (!is_game_flag(OPEN_PRINTER_FLAG))
                                    script_say(txt(R01_SAY_SOLO_TIENE_CARTUCHO_DE));
                                else
                                    script_say(txt(R01_SAY_CON_LA_TAPA_ABIERTA));
                                break;
                            case 2:
                                script_say(txt(R01_SAY_PERO_NO_LE_QUEDA));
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
                                script_say(txt(R01_SAY_NO_LE_QUEDA_TINTA));
                                break;
                            case 1:
                                script_say(txt(R01_SAY_ADEMAS_TENGO_UNOS_PROBLEMAS));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                    case USE_WITH:
                        switch (roomScript.invObject)
                        {
                            case id_fullCartridge:
                                begin_script();
                                script_say(txt(R01_SAY_AUNQUE_LE_PONGA_TINTA));
                                end_script();
                            break;
                        }
                    break;
                    case TAKE:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R01_SAY_QUE_QUIERES_QUE_ME));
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
                                if (!is_game_flag(OPEN_PRINTER_FLAG))
                                    script_move_player_to_target();
                                else
                                {
                                    script_say(txt(R01_SAY_YA_ESTA_ABIERTA));
                                    end_script();
                                }
                            break;
                            case 1:
                                script_play_sound(sd_lidOpen);
                            break;
                            case 2:
                                script_play_player_animation(ANIM_PLY_TAKE);
                                set_game_flag(OPEN_PRINTER_FLAG);
                            break;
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
                                if (is_game_flag(OPEN_PRINTER_FLAG))
                                    script_move_player_to_target();
                                else
                                {
                                    script_say(txt(R01_SAY_YA_ESTA_CERRADA));
                                    end_script();
                                }
                            break;
                            case 1:
                                script_play_sound(sd_lidClose);
                            break;
                            case 2:
                                script_play_player_animation(ANIM_PLY_TAKE);
                                clear_game_flag(OPEN_PRINTER_FLAG);
                            break;
                            default:
                                end_script();
                            break;
                        }
                    break;
                }
                break;            
            case r01_book1:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R01_SAY_LA_EDAD_PROHIBIDA));
                                break;
                            case 1:
                                script_say(txt(R01_SAY_DE_TORCUATO_LUCA_DE));
                                break;
                            default:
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
                                script_say(txt(R01_SAY_YA_TUVE_BASTANTE_CON));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                }
                break;            
            case r01_book4:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R01_SAY_MSDOS_PARA_DUMMIES));
                                break;
                            case 1:
                                script_say(txt(R01_SAY_POR_DAN_GOOKIN));
                                break;
                            default:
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
                                script_say(txt(R01_SAY_NO_LO_NECESITO));
                                break;
                            case 1:
                                script_say(txt(R01_SAY_YO_NO_SOY_DUMMY));
                            break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                }
                break;            
            case r01_book2:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R01_SAY_DEL_DEPORTE_TAMBIEN_SE));
                                break;
                            case 1:
                                script_say(txt(R01_SAY_POR_DIEGO_MARADONA));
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
                                script_take_object(&r01_object[R01_BOOK_OBJ_ID].active, GOT_BOOK_FLAG, id_book);
                                end_script();
                                break;
                        }
                        break;
                }
                break;            
            case r01_book3:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R01_SAY_ES_UN_CATALOGO_MUSICAL));
                                break;
                            case 1:
                                script_say(txt(R01_SAY_PERO_YA_NO_TENGO));
                                break;
                            default:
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
                                script_say(txt(R01_SAY_SIN_DINERO_PARA_COMPRAR));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                }
            break;
            case r01_window:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R01_SAY_LA_VENTANA_QUE_DA));
                            break;
                            case 1:
                                script_play_sound_wait(sd_dogBarf);
                                play_player_animation(ANIM_PLY_SURPRISE);
                            break;
                            case 2:
                                stop_player_animation();
                                script_say(txt(R01_SAY_OTRA_VEZ_LOS_PERROS));
                            break;
                            case 3:
                                script_say(txt(R01_SAY_MENOS_MAL_QUE_NO));
                            break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                    case USE:
                    case OPEN:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(R01_SAY_MEJOR_LA_DEJO_CERRADA));
                                break;
                            case 1:
                                script_say(txt(R01_SAY_AUNQUE_NO_GRABE_PODCASTS));
                                end_script();
                                break;
                        }
                    break;
                }
                break;            
            case R01_GAME_START_SCRIPT:
                switch(roomScript.step)
                {
                    case 0:
                        begin_script();
                        script_say(txt(R01_SAY_Y_COMO_CONSIGO_EL));
                    break;
                    case 1:
                        script_say(txt(R01_SAY_TENGO_QUE_AVERIGUARLO));
                    break;
                    case 2:
                        set_game_flag(GAME_START_FLAG);
                        end_script();
                    break;
                }
            break;
        }
    }
}
