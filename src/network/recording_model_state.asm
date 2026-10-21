.386
.model flat
_BSS SEGMENT PARA PUBLIC 'BSS'
ALIGN 8
PUBLIC ?recording_models_00e0c238@network@nr2003@@3PAEA
PUBLIC ?client_remote_model_view_00e0c7d2@network@nr2003@@3PAEA
PUBLIC ?recording_model_head_00e4d4b8@network@nr2003@@3PAEA
PUBLIC ?recording_model_count_00e4d4bc@network@nr2003@@3PAEA
PUBLIC ?recording_step_00e4d4c0@network@nr2003@@3PAEA
PUBLIC ?recording_rate_00e4d4c4@network@nr2003@@3PAEA
PUBLIC ?recording_auxiliary_00e4d4c8@network@nr2003@@3PAEA
PUBLIC ?recording_reset_words_00e56d08@network@nr2003@@3PAEA
PUBLIC ?recording_tick_00e56d20@network@nr2003@@3PAEA
?recording_models_00e0c238@network@nr2003@@3PAEA LABEL BYTE
DB 059Ah DUP (?)
?client_remote_model_view_00e0c7d2@network@nr2003@@3PAEA LABEL BYTE
DB (48*015B8h-059Ah) DUP (?)
?recording_model_head_00e4d4b8@network@nr2003@@3PAEA LABEL BYTE
DD ?
?recording_model_count_00e4d4bc@network@nr2003@@3PAEA LABEL BYTE
DD ?
?recording_step_00e4d4c0@network@nr2003@@3PAEA LABEL BYTE
DD ?
?recording_rate_00e4d4c4@network@nr2003@@3PAEA LABEL BYTE
DD ?
?recording_auxiliary_00e4d4c8@network@nr2003@@3PAEA LABEL BYTE
DB (48*032Ch) DUP (?)
?recording_reset_words_00e56d08@network@nr2003@@3PAEA LABEL BYTE
DB 018h DUP (?)
?recording_tick_00e56d20@network@nr2003@@3PAEA LABEL BYTE
DB 8 DUP (?)
_BSS ENDS
END
