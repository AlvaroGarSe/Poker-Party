TODO:
- Cambiar nombres de clases y archivos a PKP_nombre


| Clase               | Tipo         | Variables importantes                                                                                                                    |
| ------------------- | ------------ | ---------------------------------------------------------------------------------------------------------------------------------------- |
| PKP_Resource        | Resource     | id, name, description - All StringName                                                                                                   |
| ItemDef             | PKP_Resource | quality, texture, item_behavior (Ref<PKP_ItemBehabior>)                                                                                  |
| ConsumableDef       | PKP_Resource | quality, texture, consumible_behavior (Ref<PKP_ConsumibleBehavior)                                                                       |
| EventDef            | PKP_Resource | WIP                                                                                                                                      |
| ItemBehavior        | Resource     | con hooks virtuales { on_sell, on_round_end, on_card_scored...}. Crear una clase que herede de esta por cada item y asignarlo al ItemDef |
| Consumable Behavior | Resource     | con funcion on_use. Crear una clase que herede de esta por cada consumible y asignarlo al ConsumableDef                                  |
| ItemInstance        | RefCounted   | { instance_id, def, owner_id }                                                                                                           |
| ItemContext         | RefCounter   | Datos actuales de la partida que se pasan al behavior y sirve como helper { game_controller, owner, trigger, target...}                  |
| PlayerState         | RefCounted   | { player_id, chips, hand, consumables, items}                                                                                            |
| GameState           | RefCounted   | { players, deck, discard, round... }                                                                                                     |
| GameController      | Node         | reglas, ejecuta triggers y eventos                                                                                                       |
| ResourceDatabase    | Singleton    | obtener las definiciones de los consumibles, items... desde la id                                                                        |

Notas: Se puede crear una clase conjunta entre el ItemDef y el ConsumableDef y poner una nueva variable de tipo (Consumable / Item).