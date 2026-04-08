package
{
   import flash.display.*;
   import flash.events.*;
   import flash.net.*;
   import flash.text.*;
   import flash.utils.*;
   
   [Embed(source="/_assets/assets.swf", symbol="symbol502")]
   public class TrackEditor extends MovieClip
   {
      
      public var clearallbtn:SimpleButton;
      
      public var cursor0:MovieClip;
      
      public var tools:MovieClip;
      
      public var cursor1:MovieClip;
      
      public var gotomenubtn:SimpleButton;
      
      public var exiteditorbtn:SimpleButton;
      
      public var cursor2:MovieClip;
      
      public var cursor3:MovieClip;
      
      public var cursor4:SimpleButton;
      
      public var cursor5:MovieClip;
      
      public var cursor6:MovieClip;
      
      public var gridarea:MovieClip;
      
      public var createnewtrackbtn:SimpleButton;
      
      public var pieceholder:MovieClip;
      
      public var game:BTD4;
      
      public var pieces:*;
      
      public var gridSize:int = 12;
      
      public var squareSize:int = 540 / this.gridSize;
      
      public var gridArea:MovieClip;
      
      public var cursors:Array;
      
      public var currentTool:int;
      
      public var subTool:int;
      
      public var isDrawing:Boolean;
      
      public var isOnGrid:Boolean;
      
      public var tracks:Array;
      
      public var currentTrack:Array;
      
      public var levelData:Array;
      
      public function TrackEditor()
      {
         super();
         addFrameScript(0,this.frame1,1,this.frame2);
         this.currentTool = 0;
         this.subTool = "";
         this.isDrawing = false;
         this.isOnGrid = false;
         this.tracks = new Array();
         this.cursors = new Array(this.cursor0,this.cursor1,this.cursor2,this.cursor3,this.cursor4,this.cursor5,this.cursor6);
         var _loc1_:int = 1;
         while(_loc1_ < this.cursors.length)
         {
            if(_loc1_ < 2)
            {
               this.tools["cursorbtn" + _loc1_ + "_" + 1].addEventListener(MouseEvent.CLICK,this.clickChangeTool);
               this.tools["cursorbtn" + _loc1_ + "_" + 2].addEventListener(MouseEvent.CLICK,this.clickChangeTool);
               this.tools["cursorbtn" + _loc1_ + "_" + 3].addEventListener(MouseEvent.CLICK,this.clickChangeTool);
               this.tools["cursorbtn" + _loc1_ + "_" + 4].addEventListener(MouseEvent.CLICK,this.clickChangeTool);
               this.tools["cursorbtn" + _loc1_ + "_" + 5].addEventListener(MouseEvent.CLICK,this.clickChangeTool);
               this.tools["cursorbtn" + _loc1_ + "_" + 6].addEventListener(MouseEvent.CLICK,this.clickChangeTool);
               this.tools["cursorbtn" + _loc1_ + "_" + 7].addEventListener(MouseEvent.CLICK,this.clickChangeTool);
               this.tools["cursorbtn" + _loc1_ + "_" + 1].inner.gotoAndStop(1);
               this.tools["cursorbtn" + _loc1_ + "_" + 2].inner.gotoAndStop(2);
               this.tools["cursorbtn" + _loc1_ + "_" + 3].inner.gotoAndStop(3);
               this.tools["cursorbtn" + _loc1_ + "_" + 4].inner.gotoAndStop(4);
               this.tools["cursorbtn" + _loc1_ + "_" + 5].inner.gotoAndStop(5);
               this.tools["cursorbtn" + _loc1_ + "_" + 6].inner.gotoAndStop(6);
               this.tools["cursorbtn" + _loc1_ + "_" + 7].inner.gotoAndStop(7);
            }
            _loc1_++;
         }
         this.tools.startPos.addEventListener(MouseEvent.CLICK,this.clickSetToolStart);
         this.tools.endPos.addEventListener(MouseEvent.CLICK,this.clickSetToolEnd);
         this.setupArray();
      }
      
      public function clickExitEditor(param1:Event) : *
      {
         visible = false;
      }
      
      public function doNewTrack(param1:Event) : *
      {
         gotoAndStop("editor");
      }
      
      public function clearAllClick(param1:Event) : *
      {
         this.clearAll();
      }
      
      public function gotoEditorMenu(param1:Event) : *
      {
         gotoAndStop("menu");
         this.deactivateEditor();
      }
      
      public function activateEditor() : *
      {
         this.gridArea = this.gridarea;
         this.game.playarea.gotoAndStop(1);
         addEventListener(Event.ENTER_FRAME,this.editorLoop);
         addEventListener(MouseEvent.CLICK,this.clickGrid);
         this.currentTool = 0;
         this.changeTool(1,1);
         this.currentTrack = new Array();
         this.highlightPossibles();
      }
      
      public function clickChangeTool(param1:Event) : *
      {
         var _loc2_:int = int(parseInt(param1.currentTarget.name.substr(9,1)));
         var _loc3_:int = int(param1.currentTarget.name.substr(11,1));
         this.changeTool(_loc2_,_loc3_);
      }
      
      public function clickSetToolStart(param1:Event) : *
      {
         this.changeTool(5);
      }
      
      public function clickSetToolEnd(param1:Event) : *
      {
         this.changeTool(6);
      }
      
      public function changeTool(param1:int, param2:int = 0) : *
      {
         this.cursors[this.currentTool].x = 1000;
         this.currentTool = param1;
         if(param2)
         {
            this.subTool = param2;
            this.cursors[this.currentTool].inner.gotoAndStop(param2);
         }
      }
      
      public function clickGrid(param1:Event) : *
      {
         var _loc2_:int = 0;
         var _loc3_:int = 0;
         if(mouseX < 540 && mouseY < 540)
         {
            _loc2_ = this.getColFromX(mouseX);
            _loc3_ = this.getRowFromY(mouseY);
            if(this.levelData[_loc2_][_loc3_] == 0)
            {
               if(this.currentTool)
               {
                  this.createPiece(this.currentTool,_loc2_,_loc3_,this.subTool);
               }
            }
            else if(this.currentTool == 0)
            {
               this.clearCellColRow(_loc2_,_loc3_);
            }
         }
      }
      
      public function highlightPossibles() : *
      {
      }
      
      public function editorLoop(param1:Event) : *
      {
         var _loc2_:int = 0;
         var _loc3_:int = 0;
         if(mouseX < 540 && mouseY < 540)
         {
            _loc2_ = this.getColFromX(mouseX);
            _loc3_ = this.getRowFromY(mouseY);
            this.cursors[this.currentTool].x = _loc2_ * this.squareSize;
            this.cursors[this.currentTool].y = _loc3_ * this.squareSize;
         }
         else
         {
            this.cursors[this.currentTool].x = 1000;
         }
      }
      
      public function createPiece(param1:int, param2:int, param3:int, param4:int = 0) : *
      {
         var _loc5_:* = undefined;
         this.levelData[param2][param3] = param1 + "" + param4;
         if(param1 < 5)
         {
            _loc5_ = new (getDefinitionByName("editor_piece" + param1))();
            _loc5_.gotoAndStop(param4);
            _loc5_.name = "piece" + param2 + "_" + param3;
            _loc5_.x = this.getXFromCol(param2);
            _loc5_.y = this.getYFromRow(param3);
         }
         if(param1 == 5)
         {
            _loc5_ = new EntryPoint();
            _loc5_.name = "Entry";
            _loc5_.x = this.getXFromCol(param2);
            _loc5_.y = this.getYFromRow(param3);
            _loc5_.x += 22.5;
            _loc5_.y += 22.5;
         }
         if(param1 == 6)
         {
            _loc5_ = new ExitPoint();
            _loc5_.name = "Exit";
            _loc5_.x = this.getXFromCol(param2);
            _loc5_.y = this.getYFromRow(param3);
            _loc5_.x += 22.5;
            _loc5_.y += 22.5;
         }
         _loc5_.row = param3;
         _loc5_.col = param2;
         _loc5_.type = param1;
         this.pieceholder.addChild(_loc5_);
      }
      
      public function getType(param1:Number, param2:Number) : *
      {
         param1 = this.getColFromX(param1);
         param2 = this.getRowFromY(param2);
         return this.levelData[param1][param2];
      }
      
      public function clearCell(param1:Number, param2:Number) : *
      {
         var _loc3_:int = this.getColFromX(param1);
         var _loc4_:int = this.getRowFromY(param2);
         this.clearCellColRow(_loc3_,_loc4_);
      }
      
      public function clearCellColRow(param1:int, param2:int) : *
      {
         var _loc3_:MovieClip = null;
         if(this.levelData[param1][param2] != 0)
         {
            _loc3_ = this.pieceholder.getChildByName("piece" + param1 + "_" + param2);
            if(_loc3_)
            {
               this.pieceholder.removeChild(_loc3_);
            }
            this.levelData[param1][param2] = 0;
         }
      }
      
      public function clearAll() : *
      {
         var _loc2_:int = 0;
         var _loc1_:int = 0;
         while(_loc1_ < this.gridSize)
         {
            _loc2_ = 0;
            while(_loc2_ < this.gridSize)
            {
               this.clearCellColRow(_loc1_,_loc2_);
               _loc2_++;
            }
            _loc1_++;
         }
      }
      
      public function setupArray() : *
      {
         this.levelData = new Array(this.gridSize);
         i = 0;
         while(i < this.gridSize)
         {
            this.levelData[i] = new Array(this.gridSize);
            j = 0;
            while(j < this.gridSize)
            {
               this.levelData[i][j] = 0;
               ++j;
            }
            var _loc1_:* = §§findproperty(i);
            var _loc2_:* = _loc1_.i + 1;
            _loc1_.i = _loc2_;
         }
      }
      
      public function getColFromX(param1:Number) : *
      {
         return Math.floor(param1 / this.squareSize);
      }
      
      public function getRowFromY(param1:Number) : *
      {
         return Math.floor(param1 / this.squareSize);
      }
      
      public function getXFromCol(param1:int) : *
      {
         return param1 * this.squareSize;
      }
      
      public function getYFromRow(param1:int) : *
      {
         return param1 * this.squareSize;
      }
      
      public function deactivateEditor() : *
      {
         removeEventListener(Event.ENTER_FRAME,this.editorLoop);
      }
      
      public function saveTrack() : *
      {
      }
      
      public function loadTrack(param1:String) : *
      {
      }
      
      internal function frame1() : *
      {
         stop();
         this.createnewtrackbtn.addEventListener(MouseEvent.CLICK,this.doNewTrack);
         this.exiteditorbtn.addEventListener(MouseEvent.CLICK,this.clickExitEditor);
      }
      
      internal function frame2() : *
      {
         stop();
         this.gotomenubtn.addEventListener(MouseEvent.CLICK,this.gotoEditorMenu);
         this.clearallbtn.addEventListener(MouseEvent.CLICK,this.clearAllClick);
         this.activateEditor();
      }
   }
}

