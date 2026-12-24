/*
*===============================================================================================================================
* LEGEND
*-------------------------------------------------------------------------------------------------------------------------------
! Missing
& Missing unimportant
~ Revision notes
? Questions
* Section
^ Important
  Normal comment
// Deprecated code
¡ Inherited
*===============================================================================================================================
*/

/*
* MISSING
! Conventional methods
! Dunder methods
*/

//* PREPROCESSING
// Define
#define PY_SSIZE_T_CLEAN

// Include
#include <Python.h>
#include <limits.h>

//* CLASS VECTOR
// `PyTypeObject` definition
typedef struct {
    PyObject_HEAD
    void* data;
} Vector;

// Destructor
static void Vector_dealloc(Vector* self){
    free(self->data);
    Py_TYPE(self)->tp_free((PyObject*)self);
}

// Constructor
static int Vector_init(Vector* self,PyObject* args,PyObject* kwds){
    PyObject* data=NULL;
    if (!PyArg_ParseTuple(args,"O",&data)){
        return -1;
    }

    PyObject* fast_data=PySequence_Fast(data,"A sequence was expected");
    if (!fast_data) return -1;

    Py_ssize_t len=PySequence_Fast_GET_SIZE(fast_data);
    PyObject** items=PySequence_Fast_ITEMS(fast_data);
    
    PyObject* first;
    for (Py_ssize_t i=0;i<len;i++){
        if (items[i]!=Py_None){
            first=items[i];
            break;
        }
    }
    if (PyBool_Check(first)){
        int *arr=(int*)malloc(len*sizeof(int));
        if (!arr) return -1;
        self->data=arr;
        for (Py_ssize_t i=0;i<len;i++){
            arr[i]=(items[i]==Py_None)?INT_MIN:(items[i]==Py_True?1:0);
        }
    }
    else if (PyLong_Check(first)){
        int *arr=(int*)malloc(len*sizeof(int));
        if (!arr) return -1;
        self->data=arr;
        for (Py_ssize_t i=0;i<len;i++){
            if (items[i]==Py_None){
                arr[i]=INT_MIN;
            } else {
                arr[i]=PyLong_AsInt(items[i]);
            }
        }
    }
    else if (PyFloat_Check(first)){
        double *arr=(double*)malloc(len*sizeof(double));
        if (!arr) return -1;
        self->data=arr;
        for (Py_ssize_t i=0;i<len;i++){
            arr[i]=(items[i]==Py_None)?0:PyFloat_AsDouble(items[i]);
        }
    }
    else if (PyUnicode_Check(first)){
        char **arr=(char**)calloc(len,sizeof(char*));
        if (!arr) return -1;
        for (Py_ssize_t i=0;i<len;i++){
            if (items[i]==Py_None){
                arr[i]=NULL;
            } else {
                const char *utf8=PyUnicode_AsUTF8(items[i]);
                arr[i]=strdup(utf8);
            }
        }
    }
    Py_DECREF(fast_data);
    return 0;
}

// PyTypeObject
static PyTypeObject VectorType={
    PyVarObject_HEAD_INIT(NULL,0)
    .tp_name="pyrcore.core.vector.Vector",
    .tp_basicsize=sizeof(Vector),
    .tp_itemsize=0,
    .tp_flags=Py_TPFLAGS_DEFAULT|Py_TPFLAGS_BASETYPE,
    .tp_new=PyType_GenericNew,
    .tp_init=(initproc)Vector_init,
    .tp_dealloc=(destructor)Vector_dealloc
};

//* MODULE
// Module definition
static PyModuleDef vectormodule={
    PyModuleDef_HEAD_INIT,
    .m_name="pyrcore.core.vector",
    .m_size=-1
};

// Create module
PyMODINIT_FUNC PyInit_vector(void){
    PyObject *m=PyModule_Create(&vectormodule);
    if (!m) return NULL;

    if (PyModule_AddType(m,&VectorType)<0){
        Py_DECREF(m);
        return NULL;
    }
    return m;
}