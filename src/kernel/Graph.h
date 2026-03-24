// Graph.h -- Interface to the graph drawing object.

/*
 * Copyright (C) 2004 Tudor Hulubei <tudor@hulubei.net>.
 *
 * This library is free software; you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as
 * published by the Free Software Foundation; either version 2, or (at
 * your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with this library; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA,
 * 02111-1307, USA.
 */

/*
 * NOTE: This is an interal header file.
 * You should not attempt to use it directly.
 */

// $Id: Graph.h,v 1.9 2006/12/21 21:39:55 tudor Exp $

#ifndef _CSP_KERNEL_Graph_H
#define _CSP_KERNEL_Graph_H


CSP_NAMESPACE_BEGIN(csp);


/**
 * The Graph class implements an object that generates a graph of a set
 * of variables and constraints in AT&T's Graphviz DOT format.
 */
/// Generate a graph in AT&T's Graphviz DOT format.
template <class VariableIterator, class ConstraintIterator>
class Graph
{
  public:
    /**
     * Constructor.  This actually does the whole work.
     *
     * @param name the name of the graph.
     * @param wos the output stream.
     * @param bv iterator pointing at the first variable.
     * @param ev iterator pointing after the last variable.
     * @param bc iterator pointing to the first constraint.
     * @param ec iterator pointing after the last constraint.
     */
    Graph(
        const wstring& name,
        wostream& wos,
        VariableIterator bv,
        VariableIterator ev,
        ConstraintIterator bc,
        ConstraintIterator ec)
    {
        // FIXME: We should scan name() for illegal characters here!
        wos << L"graph " << name << endl << L"{" << endl;
        for (VariableIterator vi = bv; vi != ev; ++vi)
        {
            Variable& variable = (**vi);
            wos << L"    node" << variable.id() << L" [";

            if (variable.name() != L"")
                wos << L"label=\"" << variable.name()
                    << L"(" << variable.id() << L")\"";
            else
                wos << L"label=\"" << variable.id() << L"\"";

            wos << L", shape=\"" << variable.shape() << L"\""
                << L", style=\"filled\""
                << L", color=\"" << variable.color() << L"\""
                << L", fontcolor=\"" << variable.textColor() << L"\"];"
                << endl;
        }
        wos << endl;

        for (ConstraintIterator ci = bc; ci != ec; ++ci)
        {
            const csp::Constraint& constraint = **ci;

            if (constraint.isEmpty())
                continue;
            else if (constraint.isUnary())
            {
                const csp::Variable& variable =
                    **(constraint.beginVariables());
                wos << L"    node" << variable.id()
                    << L" -- node" << variable.id();
            }
            else
            {
                Constraint::variable_iterator vi = constraint.beginVariables();
                Constraint::variable_iterator vie = constraint.endVariables();
                wos << L"    node" << (**vi).id();
                for (++vi; vi != vie; ++vi)
                    wos << L" -- node" << (**vi).id();
            }

            wos << L" [label=\"" << constraint.name() << L"\""
                << L", color=\"" << constraint.color() << L"\""
                << L", fontcolor=\"" << constraint.textColor() << L"\"];"
                << endl;
        }
        wos << endl;

        wos << L"    label=\"\\n\\n" << name
            << L" Problem Graph, drawn by "
            << csp::Product() << L" " << csp::Version()
            << L", " << csp::ProductURL() << L"\";"
            << endl
            << L"    bgcolor=\"white\";"
            << endl
            << L"}"
            << endl;
    }
};


CSP_NAMESPACE_END(csp);


#endif // _CSP_KERNEL_Graph_H

// Local Variables:
// mode: C++
// End:
