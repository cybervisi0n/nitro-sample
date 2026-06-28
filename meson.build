project('nitrosdk_sample', ['c', 'cpp', 'nasm'],
    version: '1.0',
    meson_version: '>=1.10.0',
    default_options : [
        'buildtype=plain',
        'warning_level=0'
    ]
)

nitrofs_files = []

fs = import('fs')
build_target = get_option('build_target')

############################################################
###                    INCLUDE PATHS                     ###
############################################################
public_includes = include_directories('include')

############################################################
###                    COMPILER FLAGS                    ###
############################################################
if (build_target == 'arm')
c_args = [
    '-proc', 'arm946e',
    '-enum', 'int',
    '-lang', 'c99',
    '-Cpp_exceptions', 'off',
    '-gccext,on',
    '-msgstyle', 'gcc',
    '-ipa', 'file',
    '-interworking',
    '-inline', 'on,noauto',
    '-char', 'signed',
    '-nosyspath',
    '-stdinc',
    '-sym', 'on',
    '-D_MSL_RESTRICT=',
]
else
c_args = ['-g']
endif

if (build_target == 'win64')
	c_args += [
		'-w'
	]
endif

if (build_target == 'arm')
if get_option('gdb_debugging')
    c_args += [
        '-O1,p',
    ]
else
    c_args += '-O4,p'
endif
endif

add_global_arguments(c_args,
    language: 'c',
    native: (build_target == 'linux' or build_target == 'win64')
)

project_args = [
]

if(build_target != 'arm')
    project_args += [
        '-std=c99'
    ]
endif

if(build_target == 'nx')
    project_args += [
        '-D__SWITCH__',
        '-fPIC'
    ]

    add_global_arguments(['-D__SWITCH__', 
                          '-DTRACY_ENABLE',        
                          '-I/opt/devkitpro/portlibs/switch/include',
                          '-I/opt/devkitpro/libnx/include'],
        language: 'cpp',
        native: false
    )
endif

asm_args = [
    '-proc', 'arm5TE',
    '-16',
    '-gccinc'
]

if (build_target == 'arm')
link_args = [
    '-w', 'off',
    '-proc', 'arm946e',
    '-nopic',
    '-nopid',
    '-interworking',
    '-map', 'closure,unused',
    '-symtab', 'sort',
    '-msgstyle' ,'gcc',
    '-m', '_start',
    '-force_active', 'DGTi_hash2_arm4_small',
    '-sym', 'on'
]
elif (build_target == 'nx')
link_args = [
    '-specs=/opt/devkitpro/libnx/switch.specs',
    '-g',
    '-march=armv8-a+crc+crypto',
    '-mtune=cortex-a56',
    '-mtp=soft',
    '-fPIE',
    '--verbose',
    '-Wl,-Map=main.map'
]
else
link_args = [
]
endif

############################################################
###                     DEPENDENCIES                     ###
############################################################
nitrosdk_dep = dependency('NitroSDK',
    default_options: {
        'mwrap_sdk': '2.0/sp1p2',
        'sp1p3_conditionals': true,
    }
)


############################################################
###                        TOOLS                         ###
############################################################
subdir('tools')

############################################################
###                      SPEC FILES                      ###
############################################################
subdir('spec')

############################################################
###                     ARM9 BINARY                      ###
############################################################
subdir('src')

if (build_target == 'arm')
main = executable('main',
    sources: [
        project_c
    ],
    c_args: [
        project_args,
        '-thumb'
    ],
    c_pch: 'include/pch/global_pch.h',
    include_directories: [
        public_includes
    ],
    dependencies: [
        nitrosdk_dep
    ],
    link_args: [
        link_args,
        'platinum.us/main.lcf'
    ],
    link_depends: main_lcf,
    native: false
)
endif
if (build_target == 'linux')
main = executable('main',
    sources: [
        project_c
    ],
    c_args: [
        project_args,
    ],
    c_pch: 'include/pch/global_pch.h',
    include_directories: [
        public_includes
    ],
    dependencies: [
        nitrosdk_dep
    ],
    link_args: [
        link_args,
    ],
    link_depends: main_lcf,
    native: true
)
endif
if (build_target == 'win64')
ws2_32_lib = meson.get_compiler('c').find_library('ws2_32')

ws2_32_dep = declare_dependency(dependencies: [ws2_32_lib])

main = executable('main',
    sources: [
        project_c
    ],
    c_args: [
        project_args,
    ],
    c_pch: 'include/pch/global_pch.h',
    include_directories: [
        public_includes
    ],
    dependencies: [
        nitrosdk_dep,
        ws2_32_dep,
    ],
    link_args: [
        link_args,
    ],
    link_depends: main_lcf,
    native: true
)
endif
if (build_target == 'nx')
main = executable('main',
    sources: [
        project_c
    ],
    c_args: [
        project_args,
    ],
    c_pch: 'include/pch/global_pch.h',
    include_directories: [
        public_includes
    ],
    dependencies: [
        nitrosdk_dep
    ],
    link_args: [
        link_args,
    ],
    link_depends: main_lcf,
    native: false
)
endif

############################################################
###                    ARM7 BINARIES                     ###
############################################################
ichneumon_sub = subproject('NitroSDK'
    ).get_variable('ichneumon_sub')

ichneumon_sub_defs = subproject('NitroSDK'
    ).get_variable('ichneumon_sub_defs')


############################################################
###                        DS ROM                        ###
############################################################
if(build_target == 'arm')
main_nds = custom_target('main.nds',
    output: 'main.nds',
    input: [
        main,
        rom_header_template,
        icon_png,
        ichneumon_sub,
        ichneumon_sub_defs,
        nitrofs_files,
    ],
    command : [
        nitrorom_exe,
        'pack',
        '-DHEADER_TEMPLATE=@INPUT1@', # rom_header_template
        '-DICON_PNG=@INPUT2@',        # icon_png
        '-DARM7_STATIC=@INPUT3@',     # ichneumon_sub
        '-DARM7_DEFINE=@INPUT4@',     # ichneumon_sub_defs
        '--output=@OUTPUT0@',         # main.nds
        rom_ini,
        filesys_csv,
    ],
    build_by_default: true
)
elif (build_target == 'nx')
copy_files_script = files('tools/scripts/copy_pc_files.sh')

main_nds = custom_target('main.nds',
    output: 'main.nds',
    input: [
        main,
        rom_header_template,
        icon_png,
        ichneumon_sub,
        ichneumon_sub_defs,
        nitrofs_files,
    ],
    command : [
        copy_files_script,
        meson.global_build_root(),
        filesys_csv,
        'bin',
        '-nx'
    ],
    build_by_default: true
)
else
# Copy files into 'pc' folder
copy_files_script = files('tools/scripts/copy_pc_files.sh')

main_nds = custom_target('main.nds',
    output: 'main.nds',
    input: [
        main,
        rom_header_template,
        icon_png,
        ichneumon_sub,
        ichneumon_sub_defs,
        nitrofs_files,
    ],
    command : [
        copy_files_script,
        meson.global_build_root(),
        filesys_csv,
        'bin'
    ],
    build_by_default: true
)
endif

############################################################
###                   GDB HELPERS                        ###
############################################################
nef_fixer = custom_target('debug.nef',
    output: [
        'debug.nef'
    ],
    input: [
        main
    ],
    command : [
        nef_fixer_py, '@INPUT@', '@OUTPUT@'
    ]
)

ovly_mapper = custom_target('overlay.map',
    output: [
        'overlay.map'
    ],
    input: [
        main_lsf
    ],
    command : [
        overlay_mapper_py, '@INPUT@', '@OUTPUT@'
    ]
)

############################################################
###                       POSTCONF                       ###
############################################################
meson.add_postconf_script(postconf_py)
