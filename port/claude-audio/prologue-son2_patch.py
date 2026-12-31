# prologue-son2 (10 novembre) : apres prologue-son. Remet les traces [v1-livre] du livre devant les traces audio : etape-passage-v1.sh
# (port-messages) cherche « [v1-livre] demo : texte valide ». Sans « (son ... non porte) » : ces sons sont portes par prologue-son.
PATCHES["StoryBookDemo"]["edits"] += [
    (b'        std::fprintf(stderr, "[audio-prologue] livre A : SE_SY_STORYBOOK_OK\\n");\n',
     b'        std::fprintf(stderr, "[v1-livre] demo : A\\n");\n'
     b'        std::fprintf(stderr, "[audio-prologue] livre A : SE_SY_STORYBOOK_OK\\n");\n'),
    (b'            std::fprintf(stderr, "[audio-prologue] livre page suivante : SE_SY_STORYBOOK_SELECT_YES\\n");\n',
     b'            std::fprintf(stderr, "[v1-livre] demo : page suivante\\n");\n'
     b'            std::fprintf(stderr, "[audio-prologue] livre page suivante : SE_SY_STORYBOOK_SELECT_YES\\n");\n'),
    (b'            std::fprintf(stderr, "[audio-prologue] livre texte valide : SE_SY_STORYBOOK_OK\\n");\n',
     b'            std::fprintf(stderr, "[v1-livre] demo : texte valide\\n");\n'
     b'            std::fprintf(stderr, "[audio-prologue] livre texte valide : SE_SY_STORYBOOK_OK\\n");\n'),
]
