//#define DEBUGMODE

#include <string.h>
#include <stdint.h>
#include <stdbool.h>
#include <allegro.h>
#include "inv.h"
#include "globals.h"
#include "engine.h"
#include "IDATA.H"
#include "lang.h"

//initialization of inventory
void inventory_init()
{
    //initialize data
    inventory.numObjects = 0;
    inventory.page = 0;
    inventory.refresh = true;   //for redrawn
    for (int i = 0; i < MAX_INV_OBJECTS; i++)
        inventory.objIndex[i] = 0;
    
    //create inventory bitmap buffer to draw objects
    if (!inventoryImage)
        inventoryImage = create_bitmap(INV_REGION_W, INV_REGION_H);
    //clear inventory bitmap buffer
    clear_bitmap(inventoryImage);

}

#ifdef DEBUGMODE
void get_all_inv_objects()
{
    //get all inventory
    if (!debug.allInvObjects)
    {
        for (int i = 0; i < id_COUNT; i++)
        {
            inventory.objIndex[i] = i + 1;
            inventory.numObjects++;
        }
    }
    debug.allInvObjects = true;
    inventory.refresh = true;
}
#endif

//function to destroy inventory (free resources)
void inventory_destroy()
{
    TRACE("Destroy INVENTORY system\n");
    
    destroy_bitmap(inventoryImage);

    TRACE("Destroy INVENTORY system\n");
}

//add object to inventory
void inventory_add(uint8_t numObject)
{
    //ASSERT(inventory.numObjects < MAX_INV_OBJECTS);
    
    if (inventory.numObjects < MAX_INV_OBJECTS)
    {
        inventory.numObjects++;
        inventory.objIndex[inventory.numObjects - 1] = (numObject + 1);
        //go to last inventory page
        inventory.page = inventory.numObjects <= INV_OBJECTS_PER_PAGE ? 0 : ((inventory.numObjects - 1) / INV_OBJECTS_PER_ROW) - 1;                
        //refresh inventory
        inventory.refresh = true;
        TRACE("Adding numObject %i to inventory array position %i\n", numObject, inventory.numObjects - 1);
    }
    else
        //this should not happen...
        say(txt(INV_SAY_NO_ME_CABEN_MAS));
}

//remove object to inventory
void inventory_remove(uint8_t numObject)
{
    //inventory number must be higher than zero to remove
    ASSERT(inventory.numObjects > 0);

    //run for existing inventory items
    for (int i = 0; i < inventory.numObjects; i++)
    {
        //on founded
        if (inventory.objIndex[i] == (numObject + 1))
        {
            //remove inventory item
            inventory.objIndex[i] = 0;
            //run for next inventory items to move position
            for (int j = i; j < inventory.numObjects; j++)
            {
                if (j < inventory.numObjects - 1)
                    //move next item to previous
                    inventory.objIndex[j] = inventory.objIndex[j + 1];
                else
                    //clearlast item
                    inventory.objIndex[j] = 0;
            }
        }
    }

    inventory.numObjects--;
    inventory.refresh = true;
}

//draws the inventory
void inventory_draw()
{
    //if objects on inventory
    if (inventory.numObjects > 0)
    {
        //only compose the inventory if refresh flag
        if (inventory.refresh)
        {
            int invX;
            int invY;
            int objIndex;
            
            clear_bitmap(inventoryImage);
            //run for inventory objects of active page
            for (int i = 0; i < inventory.numObjects && i < INV_OBJECTS_PER_PAGE; i++)
            {
                //calculate paginated object index
                objIndex = i + (inventory.page * INV_OBJECTS_PER_ROW);
                //check limits
                if (objIndex < MAX_INV_OBJECTS)
                {
                    //if inventory pos has object
                    if (inventory.objIndex[objIndex] > 0)
                    {
                        //calculate icon position
                        invX = ((INV_ICON_X_OFFSET * (objIndex % INV_OBJECTS_PER_ROW)) + (INV_ICON_X_OFFSET>>1)) + ((objIndex % INV_OBJECTS_PER_ROW) * INV_ICON_MARGIN) - ((((BITMAP *)inventoryDataFile[inventory.objIndex[objIndex]-1].dat)->w)>>1);
                        invY = ((INV_ICON_Y_OFFSET * (objIndex / (INV_OBJECTS_PER_ROW * (inventory.page + 1)))) + (INV_ICON_Y_OFFSET>>1)) + ((objIndex / (INV_OBJECTS_PER_ROW * (inventory.page + 1))) * INV_ICON_MARGIN) - ((((BITMAP *)inventoryDataFile[inventory.objIndex[objIndex]-1].dat)->h)>>1);
                        //blit inventory icon on inventory image
                        draw_sprite(inventoryImage, (BITMAP *)inventoryDataFile[inventory.objIndex[objIndex]-1].dat, invX, invY);
                        //debug: print inv object index
                        #ifdef DEBUGMODE
                            //textprintf_centre_ex(inventoryImage, font, invX, invY, makecol(255,255,255), -1, "%i", objIndex);
                        #endif
                    }
                }
            }
            //reset refresh flag
            inventory.refresh = false;
        }
        else
        {
            //draws the last composed inventory image
            draw_sprite(buffer, inventoryImage, INV_POS_X, INV_POS_Y);
        }
    }
}

//calculate the inventory position based on colorCode
uint8_t get_inv_obj_position(uint8_t colorCode)
{
    if (colorCode > (INV_COLOR_OFFSET + INV_OBJECTS_PER_PAGE))
        return 0;
    else
        return (uint8_t)((colorCode % INV_COLOR_OFFSET) + (inventory.page * INV_OBJECTS_PER_ROW) + 1);
}

//get inventory object value based on inventory position
uint8_t get_inv_obj_id(uint8_t invPosition)
{
    return (inventory.objIndex[invPosition] - 1);
}

//get inventory object name
void get_inv_obj_name(uint8_t objIndex, char *s)
{
    //check inventory limit
    if (objIndex > inventory.numObjects || objIndex == 0)
        strcpy(s, "");
    else
    {
        //get inventory object name
        switch (inventory.objIndex[objIndex - 1] - 1)
        {
            case id_answers:
                strcpy(s, txt(INV_STR_HOJA_RESPUESTAS));
            break;
            case id_bathMat             :
                strcpy(s, txt(INV_STR_ALFOMBRILLA));
            break;
            case id_blackBrain          :
                    strcpy(s, txt(INV_STR_CEREBRO_NEGRO));
                break;
            case id_blackStarClock      :
                    strcpy(s, txt(INV_STR_RELOJ_NEGRO));
                break;
            case id_book                :
                    strcpy(s, txt(INV_STR_LIBRO));
                break;
            case id_bookSheets          :
                    strcpy(s, txt(INV_STR_HOJAS_LIBRO));
                break;
            case id_brain               :
                    strcpy(s, txt(INV_STR_CEREBRO));
                break;
            case id_califications       :
                    strcpy(s, txt(INV_STR_NOTAS));
                break;
            case id_cassette            :
                    strcpy(s, txt(INV_STR_CASETE));
                break;
            case id_coin                :
                    strcpy(s, txt(INV_STR_MONEDA));
                break;
            case id_emptyCartridge      :
                    strcpy(s, txt(INV_STR_CARTUCHO_VACIO));
                break;
            case id_folder              :
                    strcpy(s, txt(INV_STR_CARPETA));
                break;
            case id_fullCartridge       :
                    strcpy(s, txt(INV_STR_CARTUCHO_LLENO));
                break;
            case id_fullFolder          :
                    strcpy(s, txt(INV_STR_CARPETA_LLENA));
                break;
            case id_gel                 :
                    strcpy(s, txt(INV_STR_GEL));
                break;
            case id_guitar              :
                    strcpy(s, txt(INV_STR_GUITARRA));
                break;
            case id_jeans               :
                    strcpy(s, txt(INV_STR_PANTALONES));
                break;
            case id_key                 :
                    strcpy(s, txt(INV_STR_LLAVE));
                break;
            case id_knife               :
                    strcpy(s, txt(INV_STR_ESCALPELO));
                break;
            case id_money               :
                    strcpy(s, txt(INV_STR_DINERO));
                break;
            case id_oat                 :
                    strcpy(s, txt(INV_STR_AVENA));
                break;
            case id_openedEmptyCartridge:
                    strcpy(s, txt(INV_STR_CARTUCHO_VACIO));
                break;
            case id_openedFullCartridge :
                    strcpy(s, txt(INV_STR_CARTUCHO_LLENO));
                break;
            case id_paintBucket         :
                    strcpy(s, txt(INV_STR_BOTE_PINTURA));
                break;
            case id_photocopy           :
                    strcpy(s, txt(INV_STR_FOTOCOPIA));
                break;
            case id_photocopySchedule   :
                    strcpy(s, txt(INV_STR_FOTOCOPIA));
                break;
            case id_schedule            :
                    strcpy(s, txt(INV_STR_HORARIO));
                break;
            case id_sheet               :
                    strcpy(s, txt(INV_STR_HOJA));
                break;
            case id_shirt               :
                    strcpy(s, txt(INV_STR_CAMISETA));
                break;
            case id_spatula             :
                    strcpy(s, txt(INV_STR_ESPATULA));
                break;
            case id_starClock           :
                    strcpy(s, txt(INV_STR_RELOJ));
                break;
            case id_starShirt           :
                    strcpy(s, txt(INV_STR_CAMISETA));
                break;
            case id_oatMixed:
                    strcpy(s, txt(INV_STR_AVENA_VISCOSA));
                break;
            default:
                strcpy(s, "");
                break;
        }
    }
}

//funcion to update inventory script
void inventory_update()
{
    //if nothing selected
    if (roomScript.active)
    {
        //sequence actions
        switch (roomScript.object)
        {
            case id_answers:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(INV_SAY_SON_LAS_RESPUESTAS_DEL));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;                    
                }
                break;            
            case id_bathMat             :
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(INV_SAY_ES_LA_ALFOMBRILLA_DEL));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;                    
                }
                break;            
            case id_blackBrain          :
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(INV_SAY_UN_CEREBRO_PINTADO_DE));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;                    
                }
                break;            
            case id_blackStarClock      :
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(INV_SAY_EL_RELOJ_DE_COCINA));
                                break;
                            case 1:
                                script_say(txt(INV_SAY_AUN_GOTEA_LA_PINTURA));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                    case USE_WITH:
                        switch(roomScript.invObject)
                        {
                            case id_shirt:
                                start_script(STAR_SHIRT_SCRIPT);
                            break;
                        }
                    break;
                }
                break;            
            case id_book                :
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                if (get_game_var(SPORT_BOOK_VAR) == 0)
                                    script_say(txt(INV_SAY_DEL_DEPORTE_TAMBIEN_SE));
                                else
                                    roomScript.step++;
                            break;
                            case 1:
                                switch (get_game_var(SPORT_BOOK_VAR))
                                {
                                    case 0:
                                        script_say(txt(INV_SAY_CAPITULO_1_LA_PEREZA));
                                    break;
                                    case 1:
                                        script_say(txt(INV_SAY_CAPITULO_2_CUIDA_TUS));
                                    break;
                                    case 2:
                                        script_say(txt(INV_SAY_CAPITULO_3_ENFERMEDADES_DEPO));
                                    break;
                                }
                            break;
                            case 2:
                                switch (get_game_var(SPORT_BOOK_VAR))
                                {
                                    case 0:
                                        script_say(txt(INV_SAY_TODO_AQUELLO_QUE_SUPONE));
                                    break;
                                    case 1:
                                        script_say(txt(INV_SAY_RECIENTES_ESTUDIOS_DEMUESTRA));
                                    break;
                                    case 2:
                                        script_say(txt(INV_SAY_LA_MEJOR_MANERA_DE));
                                    break;
                                }
                            break;
                            case 3:
                                switch (get_game_var(SPORT_BOOK_VAR))
                                {
                                    case 0:
                                        script_say(txt(INV_SAY_DEJA_PARA_MANANA_LO));
                                    break;
                                    case 1:
                                        script_say(txt(INV_SAY_UN_CUERPO_SANO_ES));
                                    break;
                                    case 2:
                                        script_say(txt(INV_SAY_LAS_ENFERMEDADES_DE_LA));
                                    break;
                                }
                            break;
                            default:
                                if (get_game_var(SPORT_BOOK_VAR) < 2)
                                    inc_game_var(SPORT_BOOK_VAR);
                                else
                                    set_game_var(SPORT_BOOK_VAR, 0);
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
                                script_remove_inv_object(id_book);
                                break;
                            case 1:
                                script_add_inv_object(id_bookSheets);
                                play_sound(sd_paper);
                                break;
                            case 2:
                                script_say(txt(INV_SAY_HE_ARRANCADO_LAS_HOJAS));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                }
                break;            
            case id_bookSheets          :
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(INV_SAY_SON_LAS_HOJAS_ARRANCADAS));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                    case USE_WITH:
                        switch(roomScript.invObject)
                        {
                            case id_folder:
                                start_script(SPORT_WORK_SCRIPT);
                            break;
                        }
                    break;
                }
                break;            
            case id_brain               :
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(INV_SAY_SERA_ESTE_CEREBRO_DE));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                    case USE_WITH:
                        switch(roomScript.invObject)
                        {
                            case id_paintBucket:
                                start_script(BLACK_BRAIN_SCRIPT);
                            break;
                            case id_openedFullCartridge:
                                switch (roomScript.step)
                                {
                                    case 0:
                                        begin_script();
                                        script_say(txt(INV_SAY_PUEDE_SER_BUENA_IDEA));
                                    break;
                                    case 1:
                                        script_say(txt(INV_SAY_PERO_EN_EL_CARTUCHO));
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
            case id_califications       :
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(INV_SAY_SON_MIS_NOTAS_DEL));
                                break;
                            case 1:
                                if (is_game_flag(HISTORY_APPROVED_FLAG) &&
                                    is_game_flag(MATH_APPROVED_FLAG) &&
                                    is_game_flag(PE_APPROVED_FLAG))
                                {
                                    script_say(txt(INV_SAY_HE_APROBADO_TODO));
                                    end_script();
                                }
                                else
                                    script_say(txt(INV_SAY_HE_SUSPENDIDO_MATEMATICAS_HI));
                                break;
                            case 2:
                                if (is_game_flag(HISTORY_APPROVED_FLAG) ||
                                    is_game_flag(MATH_APPROVED_FLAG) ||
                                    is_game_flag(PE_APPROVED_FLAG))
                                    script_say(txt(INV_SAY_PERO_YA_HE_APROBADO));
                                else
                                    end_script();
                                break;    
                            case 3:
                                if (is_game_flag(MATH_APPROVED_FLAG))
                                    script_say(txt(INV_SAY_MATEMATICAS));
                                else
                                    roomScript.step++;
                                break;
                            case 4:
                                if (is_game_flag(HISTORY_APPROVED_FLAG))
                                {
                                    if (is_game_flag(PE_APPROVED_FLAG))
                                        script_say(txt(INV_SAY_HISTORIA));
                                    else if (is_game_flag(MATH_APPROVED_FLAG))
                                        script_say(txt(INV_SAY_E_HISTORIA));
                                    else
                                        script_say(txt(INV_SAY_HISTORIA));
                                }
                                else
                                    roomScript.step++;
                                break;
                            case 5:
                                if (is_game_flag(PE_APPROVED_FLAG))
                                {
                                    if (is_game_flag(MATH_APPROVED_FLAG) || is_game_flag(HISTORY_APPROVED_FLAG))
                                        script_say(txt(INV_SAY_Y_EDUCACION_FISICA));
                                    else
                                        script_say(txt(INV_SAY_EDUCACION_FISICA));
                                }
                                else
                                    roomScript.step++;
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;                    
                }
                break;            
            case id_cassette            :
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(INV_SAY_UN_CASETE_DEL_ULTIMO));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;                    
                }
                break;            
            case id_coin                :
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(INV_SAY_UNA_MONEDA_DE_100));
                                break;
                            case 1:
                                script_say(txt(INV_SAY_NO_ES_UNA_FORTUNA));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                    case USE_WITH:
                        switch (roomScript.invObject)
                        {
                            case id_money:
                                switch (roomScript.step)
                                {
                                    case 0:
                                        begin_script();
                                        start_script(COMBINE_MONEY_SCRIPT);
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
            case id_emptyCartridge      :
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(INV_SAY_UN_CARTUCHO_DE_TINTA));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                    case USE_WITH:
                        switch (roomScript.invObject)
                        {
                            case id_knife:
                                start_script(OPEN_EMPTY_CARTRIDGE_SCRIPT);
                            break;
                        }
                    break;
                }
                break;            
            case id_folder              :
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(INV_SAY_UNA_CARPETA_VERDE_MUY));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                    case USE_WITH:
                        switch(roomScript.invObject)
                        {
                            case id_bookSheets:
                                start_script(SPORT_WORK_SCRIPT);
                            break;
                        }
                    break;
                }
                break;            
            case id_fullCartridge       :
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(INV_SAY_UN_CARTUCHO_DE_TINTA_2));
                                break;
                            case 1:
                                script_say(txt(INV_SAY_PARECE_QUE_AUN_TIENE));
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
                                script_say(txt(INV_SAY_ESTA_MUY_DURO_NO));
                                break;
                            case 1:
                                script_say(txt(INV_SAY_NECESITARIA_UTILIZAR_ALGO));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                    case USE_WITH:
                        switch(roomScript.invObject)
                        {
                            case id_knife:
                                start_script(OPEN_FULL_CARTRIDGE_SCRIPT);
                            break;
                            case id_starClock:
                                begin_script();
                                script_say(txt(INV_SAY_DEBERIA_ABRIR_DE_ALGUNA));
                                end_script();
                            break;
                        }
                    break;
                }
                break;            
            case id_fullFolder          :
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(INV_SAY_LA_CARPETA_ESTA_LLENA));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;                    
                }
                break;            
            case id_gel                 :
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch(roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(INV_SAY_UN_BOTE_LLENO_DE));
                                break;
                            case 1:
                                script_say(txt(INV_SAY_PARECE_BASTANTE_VISCOSO));
                                break;
                            default:
                                end_script();
                                break;
                        }
                        break;
                    case USE_WITH:
                        switch(roomScript.invObject)
                        {
                            case id_oat:
                                start_script(OAT_MIXED_SCRIPT);
                            break;
                        }
                    break;
                }
                break;            
            case id_guitar              :
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(INV_SAY_GUITARRA));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;                    
                }
                break;            
            case id_jeans               :
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(INV_SAY_ESPERO_QUE_NADIE_NECESITARA));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;                    
                }
                break;            
            case id_key                 :
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(INV_SAY_LA_LLAVE_DEL_ALMACEN));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;                    
                }
                break;            
            case id_knife               :
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(INV_SAY_UN_ESCALPELO_AFILADO));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                    case USE_WITH:
                        switch(roomScript.invObject)
                        {
                            case id_fullCartridge:
                                start_script(OPEN_FULL_CARTRIDGE_SCRIPT);
                            break;
                            case id_emptyCartridge:
                                start_script(OPEN_EMPTY_CARTRIDGE_SCRIPT);
                            break;
                        }
                    break;
                }
                break;            
            case id_money               :
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(INV_SAY_4900_PELAS_QUE_MI));
                                break;
                            case 1:
                                script_say(txt(INV_SAY_ME_FALTAN_100_PESETAS));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                    case USE_WITH:
                        switch (roomScript.invObject)
                        {
                            case id_coin:
                                switch (roomScript.step)
                                {
                                    case 0:
                                        begin_script();
                                        start_script(COMBINE_MONEY_SCRIPT);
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
            case id_oat                 :
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(INV_SAY_UNA_CAJA_DE_COPOS));
                                break;
                            case 1:
                                script_say(txt(INV_SAY_PONE_QUE_SON_COPOS));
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
                                script_say(txt(INV_SAY_ESTOS_GRANOS_DE_AVENA));
                                break;
                            case 1:
                                script_say(txt(INV_SAY_DEBERIA_MEZCLARLOS_CON_ALGO));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    case USE_WITH:
                        switch(roomScript.invObject)
                        {
                            case id_gel:
                                start_script(OAT_MIXED_SCRIPT);
                            break;
                        }
                    break;
                }
                break;            
            case id_openedEmptyCartridge:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(INV_SAY_UN_CARTUCHO_DE_TINTA_3));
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
                                script_say(txt(INV_SAY_EL_CARTUCHO_NO_TIENE));
                                end_script();
                            break;
                        }
                    break;
                }
                break;            
            case id_openedFullCartridge :
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(INV_SAY_UN_CARTUCHO_DE_TINTA_4));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                    case USE_WITH:
                        switch(roomScript.invObject)
                        {
                            case id_starClock:
                                start_script(BLACK_STAR_CLOCK_SCRIPT);
                            break;
                            case id_brain:
                                switch (roomScript.step)
                                {
                                    case 0:
                                        begin_script();
                                        script_say(txt(INV_SAY_PUEDE_SER_BUENA_IDEA));
                                    break;
                                    case 1:
                                        script_say(txt(INV_SAY_PERO_EN_EL_CARTUCHO));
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
            case id_paintBucket:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(INV_SAY_ES_UN_BOTE_DE));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                    case USE_WITH:
                        switch(roomScript.invObject)
                        {
                            case id_brain:
                                start_script(BLACK_BRAIN_SCRIPT);
                            break;
                            case id_starClock:
                                switch (roomScript.step)
                                {
                                    case 0:
                                        begin_script();
                                        script_say(txt(INV_SAY_LA_IDEA_DE_PINTAR));
                                    break;
                                    case 1:
                                        script_say(txt(INV_SAY_PERO_NO_NECESITO_TANTA));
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
            case id_photocopy           :
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(INV_SAY_UNA_FOTOCOPIA_DE_LA));
                                break;
                            case 1:
                                script_say(txt(INV_SAY_ADEMAS_CREO_QUE_ES));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;                    
                }
                break;            
            case id_photocopySchedule   :
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(INV_SAY_ES_UNA_FOTOCOPIA_DE));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;                    
                }
                break;            
            case id_schedule            :
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(INV_SAY_ES_EL_HORARIO_DEL));
                                break;
                            case 1:
                                script_say(txt(INV_SAY_NO_SE_PARA_QUE));
                            break;
                            default:
                                end_script();
                                break;
                        }
                    break;                    
                }
                break;            
            case id_sheet               :
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(INV_SAY_UNA_HOJA_VACIA));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;                    
                }
                break;            
            case id_shirt               :
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(INV_SAY_YO_TENGO_UNA_CAMISETA));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                    case USE_WITH:
                        switch(roomScript.invObject)
                        {
                            case id_blackStarClock:
                                start_script(STAR_SHIRT_SCRIPT);
                            break;
                            case id_starClock:
                                switch (roomScript.step)
                                {
                                    case 0:
                                        begin_script();
                                        change_player_dir(DIR_FRONT);
                                        script_say(txt(INV_SAY_YA_ESTA));
                                    break;
                                    case 1:
                                        script_say(txt(INV_SAY_ESO_ES_LO_QUE));
                                    break;
                                    case 2:
                                        script_wait(5);
                                    break;
                                    case 3:
                                        script_say(txt(INV_SAY_ESPERABAS_QUE_POR_JUNTAR));
                                    break;
                                    case 4:
                                        script_wait(5);
                                    break;
                                    case 5:
                                        script_say(txt(INV_SAY_ASI_POR_ARTE_DE));
                                    break;
                                    case 6:
                                        script_wait(5);
                                    break;
                                    case 7:
                                        script_say(txt(INV_SAY_QUE_POR_ACERCARLO_SE));
                                    break;
                                    case 8:
                                        script_wait(5);
                                    break;
                                    case 9:
                                        script_say(txt(INV_SAY_CREO_QUE_NO));
                                    break;
                                    default:
                                        change_player_dir(DIR_RIGHT);
                                        end_script();
                                    break;
                                }
                            break;
                        }
                    break;
                }
                break;            
            case id_spatula             :
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(INV_SAY_UNA_ESPATULA_DE_COCINA));
                            break;
                            case 1:
                                script_say(txt(INV_SAY_O_CUALQUIER_COSA_VISCOSA));
                            break;
                            default:
                                end_script();
                            break;
                        }
                    break;
                    case USE_WITH:
                        switch(roomScript.invObject)
                        {
                            case id_oatMixed:
                                start_script(APPLY_OAT_SCRIPT);
                            break;
                        }
                    break;
                }
                break;            
            case id_starClock           :
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(INV_SAY_UN_ESTUPIDO_RELOJ_DE));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                    case USE_WITH:
                        switch(roomScript.invObject)
                        {
                            case id_openedFullCartridge:
                                start_script(BLACK_STAR_CLOCK_SCRIPT);
                            break;
                            case id_shirt:
                                begin_script();
                                script_say(txt(INV_SAY_ESPERABAS_QUE_POR_JUNTAR));
                                end_script();
                            break;
                            case id_fullCartridge:
                                begin_script();
                                script_say(txt(INV_SAY_DEBERIA_ABRIR_DE_ALGUNA));
                                end_script();
                            break;
                            case id_openedEmptyCartridge:
                                begin_script();
                                script_say(txt(INV_SAY_EL_CARTUCHO_NO_TIENE));
                                end_script();
                            break;
                            case id_paintBucket:
                                switch (roomScript.step)
                                {
                                    case 0:
                                        begin_script();
                                        script_say(txt(INV_SAY_LA_IDEA_DE_PINTAR));
                                    break;
                                    case 1:
                                        script_say(txt(INV_SAY_PERO_NO_NECESITO_TANTA));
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
            case id_starShirt           :
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(INV_SAY_UNA_CAMISETA_CON_UNA));
                                break;
                            case 1:
                                script_say(txt(INV_SAY_AHORA_SI_QUE_ES));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;                    
                }
                break;
            case id_oatMixed:
                switch(roomScript.verb)
                {
                    case LOOK:
                        switch (roomScript.step)
                        {
                            case 0:
                                begin_script();
                                script_say(txt(INV_SAY_SON_LOS_COPOS_DE));
                                break;
                            case 1:
                                script_say(txt(INV_SAY_HAN_FORMADO_UNA_MASA));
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
                                script_say(txt(INV_SAY_NO_QUERRIA_TOCAR_ESTA));
                                break;
                            case 1:
                                script_say(txt(INV_SAY_NECESITARIA_ALGO_CON_LO));
                                break;
                            default:
                                end_script();
                                break;
                        }
                    break;
                    case USE_WITH:
                        switch(roomScript.invObject)
                        {
                            case id_spatula:
                                start_script(APPLY_OAT_SCRIPT);
                            break;
                        }
                    break;
                }
                break;            
            case BLACK_BRAIN_SCRIPT:
                switch(roomScript.step)
                {
                    case 0:
                        begin_script();
                        play_sound_rnd(sd_paint);
                        script_combine_inv_object(id_brain, id_paintBucket, id_blackBrain);
                    break;
                    case 1:
                        script_say(txt(INV_SAY_AHORA_TENGO_UN_BONITO));
                    break;
                    default:
                        end_script();
                    break;
                }
            break;
            case BLACK_STAR_CLOCK_SCRIPT:
                switch(roomScript.step)
                {
                    case 0:
                        begin_script();
                        play_sound_rnd(sd_greasy);
                        script_combine_inv_object(id_starClock, id_openedFullCartridge, id_blackStarClock);
                    break;
                    case 1:
                        script_say(txt(INV_SAY_EL_RELOJ_CON_FORMA));
                    break;
                    case 3:
                        script_say(txt(INV_SAY_Y_LA_PINTURA_AUN));
                    break;
                    default:
                        end_script();
                    break;
                }
            break;
            case OPEN_FULL_CARTRIDGE_SCRIPT:
                switch(roomScript.step)
                {
                    case 0:
                        begin_script();
                        script_combine_inv_object(id_fullCartridge, 0, id_openedFullCartridge);
                    break;
                    case 1:
                        script_say(txt(INV_SAY_HE_PODIDO_ABRIR_EL));
                    break;
                    default:
                        end_script();
                    break;
                }
            break;
            case STAR_SHIRT_SCRIPT:
                switch(roomScript.step)
                {
                    case 0:
                        begin_script();
                        play_sound_rnd(sd_paint);
                        script_combine_inv_object(id_shirt, id_blackStarClock, id_starShirt);
                    break;
                    case 1:
                        script_say(txt(INV_SAY_EL_RELOJ_CUBIERTO_DE));
                    break;
                    default:
                        end_script();
                    break;
                }
            break;
            case OAT_MIXED_SCRIPT:
                switch(roomScript.step)
                {
                    case 0:
                        begin_script();
                        play_sound_rnd(sd_paint);
                        script_combine_inv_object(id_gel, id_oat, id_oatMixed);
                    break;
                    case 1:
                        script_say(txt(INV_SAY_LOS_COPOS_DE_AVENA));
                    break;
                    default:
                        end_script();
                    break;
                }
            break;
            case SPORT_WORK_SCRIPT:
                switch(roomScript.step)
                {
                    case 0:
                        begin_script();
                        script_combine_inv_object(id_bookSheets, id_folder, id_fullFolder);
                        play_sound(sd_paper);
                    break;
                    case 1:
                        script_say(txt(INV_SAY_HE_METIDO_LAS_HOJAS));
                    break;
                    default:
                        end_script();
                    break;
                }
            break;
            case APPLY_OAT_SCRIPT:
                switch(roomScript.step)
                {
                    case 0:
                        begin_script();
                        if (!is_game_flag(INFO_SPORT_WORK_FLAG))
                        {
                            script_say(txt(INV_SAY_LA_IDEA_DE_PRINGARME));
                            end_script();
                        }
                        else if (get_actual_room() != PE_OFFICE_ROOM_NUM)
                        {
                            script_say(txt(INV_SAY_SI_ME_PONGO_ESTA));
                        }
                        else
                            script_remove_inv_object(id_oatMixed);
                    break;
                    case 1:
                        if (get_actual_room() != PE_OFFICE_ROOM_NUM)
                            script_say(txt(INV_SAY_PERO_NO_DEBERIA_HACER));
                        else
                            script_move_player(200, 142);
                    break;
                    case 2:
                        if (get_actual_room() != PE_OFFICE_ROOM_NUM)
                            end_script();
                        else
                        {
                            change_player_dir(DIR_RIGHT);
                            script_play_player_animation(ANIM_PLY_APPLY_OAT_1);
                        }
                    break;
                    case 3:
                        play_player_animation(ANIM_PLY_APPLY_OAT_STILL);
                        script_play_sound_wait(sd_paint);
                    break;
                    case 4:
                        script_play_player_animation(ANIM_PLY_APPLY_OAT_2);
                    break;
                    case 5:
                        script_play_player_animation(ANIM_PLY_APPLY_OAT_STILL_2);
                    break;
                    default:
                        set_game_flag(SHOW_DISEASE_FLAG);
                        set_game_flag(APPLIED_OAT_FLAG);
                        end_script();
                    break;
                }
            break;
            case COMBINE_MONEY_SCRIPT:
                switch(roomScript.step)
                {
                    case 0:
                        begin_script();
                        script_combine_inv_object(id_money, id_coin, id_guitar);
                    break;
                    case 1:
                        script_say(txt(INV_SAY_POR_FIN));
                    break;
                    case 2:
                        script_say(txt(INV_SAY_YA_TENGO_EL_DINERO));
                    break;
                    case 3:
                        set_game_flag(GAME_END_FLAG);
                        end_script();
                    default:
                        end_script();
                    break;
                }
            break;
            case OPEN_EMPTY_CARTRIDGE_SCRIPT:
                switch(roomScript.step)
                {
                    case 0:
                        begin_script();
                        set_game_flag(OPENED_EMPTY_CARTRIDGE_FLAG);
                        script_combine_inv_object(id_emptyCartridge, 0, id_openedEmptyCartridge);
                    break;
                    case 1:
                        script_say(txt(INV_SAY_HE_PODIDO_ABRIR_EL_2));
                    break;
                    case 2:
                        script_say(txt(INV_SAY_NO_CREO_QUE_ME));
                    break;
                    default:
                        end_script();
                    break;
                }
            break;
        }
    }
}
