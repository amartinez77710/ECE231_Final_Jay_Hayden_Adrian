#include "acequia_manager.h"
#include "gate_controller.h"
#include <iostream>



void solveProblems(WaterManager& manager){

	GateController* ctrl = manager.getController();

	if (!ctrl) return;
	
	
	while (!manager.allResidentsSatisfied() && manager.hasStepsRemaining()){
        int step = manager.getStepCount();


	//Our group decided that 3 time intervals will help us achieve a high score
	//First Time Interval
        if (step <= 13)	
	
	
        {

            
	    //Check Gate Status for first interval	
	    ctrl->setOpening("CHK-1", 0.35);
	    ctrl->setOpening("CHK-2", 0.1);

            //Opening the first 5 resident turn outs
	    //1A, 1B, 1C were priority to fill first, 2A and 2B are only slightly opened to prevent spills
            ctrl->setOpening("TO-1A", 1);
            ctrl->setOpening("TO-1B", 1);
            ctrl->setOpening("TO-1C", 1);
            ctrl->setOpening("TO-2A", 1);
            ctrl->setOpening("TO-2B", 1);

	    //Keeping 3A closed for this interval
            ctrl->closeGate("TO-3A");
        }


	if(13 < step && step < 27)
	{

	        //Check Gate Status for Second interval
		ctrl->setOpening("CHK-1", 0.8);
		ctrl->setOpening("CHK-2", 0.5);

		/*//Closing first 3 residents (not priority this interval)
		ctrl->closeGate("TO-1A");
		ctrl->closeGate("TO-1B");
		ctrl->closeGate("TO-1C");
		*/

		//Keeping first 3 residents open to avoid spellage in reach 1
		 ctrl->setOpening("TO-1A", 0.2);
		 ctrl->setOpening("TO-1B", 0.2);
		 ctrl->setOpening("TO-1C", 0.2);

		//2A and 2B are priority, with 3A receiving water slightly
		ctrl->setOpening("TO-2A", 1);
		ctrl->setOpening("TO-2B", 1);
		ctrl->setOpening("TO-3A", 0.5);
	}

	if(27 < step)
	{

		//Check Gate Status for Third interval
		ctrl->setOpening("CHK-2", 1);
		
		//Closing 2A and 2B, (3A priority)	
		ctrl->closeGate("TO-2A");
		ctrl->closeGate("TO-2B");

		//Opening last resident turn out
		ctrl->setOpening("TO-3A", 1);
	}
		

        std::cout<<"Step: " <<step <<std::endl;
        manager.printNetworkReport();
		
        //this moves the step forward
        manager.step();
    }
}
