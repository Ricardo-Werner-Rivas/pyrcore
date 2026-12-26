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

//* PREPROCESSING
// Define
#define PY_SSIZE_T_CLEAN

// Include
#include <Python.h>
#include <limits.h>

//* STORAGE CLASS
// `CStorage` struct
typedef struct {
    PyObject_HEAD
    void* data;
    int type;
    char* type_name;
    Py_ssize_t len;
    int dim;
    int shape[2];
    char formatting;
} CStorage;

// Destructor
static void CStorage_dealloc(CStorage* self){
    free(self->data);
    Py_TYPE(self)->tp_free((PyObject*)self);
}

// Constructor
static int CStorage_init(CStorage* self,PyObject* args,PyObject* kwds){
    PyObject* data=NULL;
    PyTypeObject* type=NULL;
    PyObject* dim=PyLong_FromLong(1);
    PyObject* shape=NULL;
    static char* kwlist[]={"data","type","dim","shape",NULL};
    if (!PyArg_ParseTupleAndKeywords(args,kwds,"OO!|OO",kwlist,&data,&PyType_Type,&type,&dim,&shape)) return -1;

    PyObject* fast_data=PySequence_Fast(data,"A sequence was expected");
    if (!fast_data) return -1;

    Py_ssize_t len=PySequence_Fast_GET_SIZE(fast_data);
    PyObject** items=PySequence_Fast_ITEMS(fast_data);
    PyObject** shape_items=PySequence_Fast_ITEMS(PySequence_Fast(shape,"A sequence was expected"));

    self->len=len;
    self->type_name=type->tp_name;
    self->type=type->tp_name=="bool"?0:(type->tp_name=="int"?1:(type->tp_name=="float"?2:type->tp_name=="str"?3:-1));
    self->shape[0]=shape==NULL?1:PyLong_AsInt(shape_items[0]);
    self->shape[1]=shape==NULL?len:PyLong_AsInt(shape_items[1]);
    
    switch(self->type){
        case 0:{
            self->formatting="N";
            int* arr=(int*)malloc(len*sizeof(int));
            if (!arr) return -1;
            self->data=arr;
            for (Py_ssize_t i=0;i<len;i++){
                arr[i]=items[i]==Py_True?1:0;
            }
        }
        case 1:{
            self->formatting="i";
            int* arr=(int*)malloc(len*sizeof(int));
            if (!arr) return -1;
            self->data=arr;
            for (Py_ssize_t i=0;i<len;i++){
                arr[i]=PyLong_AsInt(items[i]);
            }
        }
        case 2:{
            self->formatting="d";
            double* arr=(double*)malloc(len*sizeof(double));
            if (!arr) return -1;
            self->data=arr;
            for (Py_ssize_t i=0;i<len;i++){
                arr[i]=PyFloat_AsDouble(items[i]);
            }
        }
        case 3:{
            self->formatting="s";
            char** arr=(char**)calloc(len,sizeof(char*));
            if (!arr) return -1;
            self->data=arr;
            for (Py_ssize_t i=0;i<len;i++){
                const char* utf8=PyUnicode_AsUTF8(items[i]);
                arr[i]=strdup(utf8);
            }
        }
        default:{
            self->formatting="O";
            PyObject** arr=(PyObject**)PyMem_Malloc(len*sizeof(PyObject*));
            if (!arr) return -1;
            self->data=arr;
            for (Py_ssize_t i=0;i<len;i++){
                arr[i]=items[i];
            }
        }
    }
    Py_DECREF(fast_data);
    return 0;
}

//* BUFFER PROTOCOL
// `bf_getbuffer`


// `bf_releasebuffer`


//* INDEXATION
// `__getitem__`


// `__setitem__`
