/* jdk_xml.h - subconjunto de javax.xml.parsers / org.w3c.dom usado pelo XMLBattleAnimationEngine.
 * Implementacao em Tools/templates/j2c_xml.c (parser XML minimo: elementos, atributos, texto, CDATA, comentarios, entidades).
 * Os tipos usam os mesmos nomes de struct que o j2c_types.h gera (Element, NodeList, Document, DocumentBuilder). */
#ifndef JDK_XML_H
#define JDK_XML_H
#include <stdint.h>
#include <stdbool.h>

typedef struct Element {
    int32_t kind;                      /* 1 = elemento, 3 = texto/CDATA */
    char *name, *text;                 /* tag / conteudo (texto: so em kind 3; elemento: concatenacao dos descendentes sob demanda) */
    int32_t nattr; char **an, **av;    /* atributos */
    struct Element *parent;
    int32_t nch, cch; struct Element **ch;
} Element;
typedef struct NodeList { int32_t n; Element **v; } NodeList;
typedef struct Document { Element *root; } Document;
typedef struct DocumentBuilderFactory { int32_t unused; } DocumentBuilderFactory;
typedef struct DocumentBuilder { int32_t unused; } DocumentBuilder;
struct File;

DocumentBuilderFactory *DocumentBuilderFactory_newInstance(void);
DocumentBuilder *DocumentBuilderFactory_newDocumentBuilder(DocumentBuilderFactory *f);
Document *DocumentBuilder_parse(DocumentBuilder *b, struct File *file);      /* lanca IOException/FileNotFoundException se nao der */
Element *Document_getDocumentElement(Document *d);
const char *Element_getAttribute(Element *e, const char *name);               /* "" se nao existe (como no DOM) */
bool Element_hasAttribute(Element *e, const char *name);
const char *Element_getTagName(Element *e);
NodeList *Element_getElementsByTagName(Element *e, const char *name);         /* descendentes, em ordem de documento */
NodeList *Element_getChildNodes(Element *e);
const char *Element_getTextContent(Element *e);
Element *Element_getParentNode(Element *e);
int32_t NodeList_getLength(NodeList *l);
Element *NodeList_item(NodeList *l, int32_t i);
bool Element_isElement(const void *n);   /* instanceof Element */
#endif
