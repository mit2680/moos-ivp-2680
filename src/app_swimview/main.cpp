/*****************************************************************/
/*    NAME: Michael Benjamin                                     */
/*    ORGN: Dept of Mechanical Eng / CSAIL, MIT Cambridge MA     */
/*    FILE: main.cpp                                             */
/*    DATE: Apr 27th, 2023                                       */
/*                                                               */
/* This file is part of MOOS-IvP                                 */
/*                                                               */
/* MOOS-IvP is free software: you can redistribute it and/or     */
/* modify it under the terms of the GNU General Public License   */
/* as published by the Free Software Foundation, either version  */
/* 3 of the License, or (at your option) any later version.      */
/*                                                               */
/* MOOS-IvP is distributed in the hope that it will be useful,   */
/* but WITHOUT ANY WARRANTY; without even the implied warranty   */
/* of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See  */
/* the GNU General Public License for more details.              */
/*                                                               */
/* You should have received a copy of the GNU General Public     */
/* License along with MOOS-IvP.  If not, see                     */
/* <http://www.gnu.org/licenses/>.                               */
/*****************************************************************/

#include <iostream>
#include "SWIM_GUI.h"
#include "MBUtils.h"
#include "OpenURL.h"
#include "SwimView_Info.h"

using namespace std;

void idleProc(void *);

//--------------------------------------------------------
// Procedure: main()

int main(int argc, char *argv[])
{
  string tif_file = "MIT_SP.tif";  // default

  Fl::add_idle(idleProc);
  SWIM_GUI* gui = new SWIM_GUI(1100, 800, "swimview");

  for(int i=1; i<argc; i++) {
    string argi  = argv[i];
    
    bool handled = true;
    if((argi == "-v") || (argi == "--version"))
      showReleaseInfoAndExit();
    else if((argi == "-h") || (argi == "--help"))
      showHelpAndExit();
    else if((argi == "mit") || (argi=="charles"))
      tif_file = "MIT_SP.tif";
    else if((argi == "forrest-lake") || (argi=="fl"))
      tif_file = "forrest19.tif";
    else if((argi == "--athens") || (argi=="-a")) {
      tif_file = "moos_georef_20260616_081356.tif";
      gui->m_swim_viewer->setLocation("athens");
      gui->m_swim_viewer->setZoom(0.960);
      gui->m_swim_viewer->setParam("set_pan_x", -300);
      gui->m_swim_viewer->setParam("set_pan_y", -120);
    }
    else if(strEnds(argi, ".txt"))
      handled = gui->m_swim_viewer->readSwimFile(argi);      
    else if((argi=="-w") || (argi == "--web") || (argi=="-web"))
      openURLX("https://oceanai.mit.edu/ivpman/apps/swimview");
    else if(strEnds(argi, ".tif"))
      tif_file = argi;
    else 
      gui->m_swim_viewer->readGeomFile(argi);      
    
    if(!handled)
      return(1);
  }

    
  
  if(gui->m_swim_viewer->size() == 0) {
    cout << "No provided swimfile has been found" << endl;
    return(1);
  }
  
  gui->m_swim_viewer->setParam("tiff_file", tif_file);
  gui->updateXY();

  return Fl::run();
}

//--------------------------------------------------------
// Procedure: idleProc()

void idleProc(void *)
{
  Fl::flush();
  millipause(10);
}









